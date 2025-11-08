#include "GameController.hpp"

#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

#include <iostream> 
#include <algorithm>


GameController::GameController()
    : ball(windowWidth / 2, windowHeight / 2, ballSpeed, -ballSpeed),
      racket(windowWidth / 2 - racketWidth / 2, windowHeight - 30) {

    initAllegro();
    loadFonts();
    renderer = new GameRenderer(font, fontResult, fontNumber);
    highScore = loadHighScore();

    balls.clear();
    balls.emplace_back(ball);
}

GameController::~GameController() {
    cleanup();
}

void GameController::initAllegro() {
    al_init();
    al_install_keyboard();
    al_install_mouse();
    al_init_font_addon();
    al_init_ttf_addon();
    al_init_primitives_addon();

    display = al_create_display(static_cast<int>(windowWidth),
                                static_cast<int>(windowHeight));
    
    timer = al_create_timer(frameTime);

    queue = al_create_event_queue();

    // Enregistrer les sources d’événements
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_mouse_event_source());
}

void GameController::loadFonts() {
    font = al_load_font(fontPath, 30, 0);
    fontResult = al_load_font(fontResultPath, 50, 0);
    fontNumber = al_load_font(FontNumberPath, 20, 0);
}

int GameController::loadHighScore() {
    // Ouvre le fichier en lecture
    std::ifstream file(highScoreFilePath);

    int score = 0;
    if (file.is_open()) {
        // Lit le score à partir du fichier
        file >> score;
        file.close();
    }
    return score;
}

void GameController::saveHighScore(int score) {
    // Ouvre le fichier en écriture
    std::ofstream file(highScoreFilePath);

    if (file.is_open()) {
        // Écrit le meilleure score dans le fichier
        file << score;
        file.close();
    }
}

void GameController::updateHighScore() {
    if (state.score > highScore) {
        highScore = state.score;
        saveHighScore(highScore);
    }
}

void GameController::startScreen() {
    while (!gameStarted) {
        renderer->drawStartScreen();

        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);
        // Appuyer sur la barre d'espace pour commencer le jeu
        if (event.type == ALLEGRO_EVENT_KEY_DOWN && 
            event.keyboard.keycode == ALLEGRO_KEY_SPACE)
            gameStarted = true;
    }
}

void GameController::loadLevel(const std::string& filename) {
    newLevelClear();
    std::ifstream file(filename);
    std::string line;
    int row = 0;

    while (getline(file, line)) {
        for (size_t col = 0; col < line.size(); ++col) {
            char ch = line[col];

            if (isdigit(ch)) {
                int code = ch - '0';   // Conversion en entier
                addBrick(static_cast<int>(col), row, colors[code], colorsPoints[code], BrickType::NORMAL);
            } else if (ch == 'S') {
                addBrick(static_cast<int>(col), row, COLOR_SILVER, silverPoint, BrickType::SILVER);
            } else if (ch == 'G') {
                addBrick(static_cast<int>(col), row, COLOR_GOLD, goldPoint, BrickType::GOLD);
            } else if (isalpha(ch)) {
                addBrick(static_cast<int>(col), row, COLOR_WHITE, bonusPoint, BrickType::BONUS, charToBonusType(ch));
            }
        }
        ++row;
    }
}

void GameController::addBrick(int col, int row,
                               ALLEGRO_COLOR color, int points,
                               BrickType type, BonusType bonus) {
    bricks.emplace_back(
        static_cast<float>(col) * brickWidth,
        static_cast<float>(row) * brickHeight + topSpace,
        false,
        color,
        points,
        type,
        bonus
    );
}

void GameController::newLevelClear() {
    bricks.clear();
    balls.clear(); 
    balls.emplace_back(ball);
    ball.reset();
    racket.reset();
    bonuses.clear();
}

void GameController::goPreviousLevel() {
    if (state.currentLevel > 0) {
        state.currentLevel--;
        loadLevel(levelFilePaths[state.currentLevel]);
    }
}

void GameController::goNextLevel() {
    if (state.currentLevel < static_cast<int>(levelFilePaths.size()) - 1) {
        state.currentLevel++;
        state.beforeLevel = true;
    }
}

void GameController::restartGame() {
    state.reset();
    // Si un bonus était en vigueur, on l'annule
    if (currentBonus != BonusType::NONE) {
        cancelCurrentBonus();
        currentBonus = BonusType::NONE;
    }
    loadLevel(levelFilePaths[state.currentLevel]);
}

void GameController::destroyBrick(Brick& brick) {
    state.score += brick.getPoint();
    renderer->loadScorePopup(brick.getPoint(), brick.getColor());

    // Ignorer le reste si bonus Interruption
    if (multiActive && balls.size() > 1) return;

    // Si la brique contient un bonus
    if (brick.getBonusType() != BonusType::NONE) {
        bonuses.emplace_back(
                brick.getX() + brickWidth / 2,
                brick.getY() + brickHeight,
                brick.getBonusType());
    }
}

bool GameController::isAllBricksDestroyed() {
    for (const auto& brick : bricks) {
        if (!brick.isTouched() && !brick.isGold()) return false;
    }
    return true;
}

void GameController::processEvent(ALLEGRO_EVENT& event) {
    if (event.type == ALLEGRO_EVENT_TIMER) {
        timerEvent();

    } else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
        keyDownEvent(event);

    } else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) {
        racket.mouseMove(static_cast<float>(event.mouse.x) - racket.getWidth() / 2.0f);

    } else if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
        state.running = false;
    }
}

void GameController::timerEvent() {
    // Ne pas gérer d'évenements si on est dans l'écran avant niveau
    if (state.beforeLevel) return; 

    if (!state.gameOver && !state.win) {
        handleBallMovement();
        handleBallSpeed();
        updateLasers();
        checkLaserCollisions();
        cleanLasers();
        checkBallOutOfScreen();
        handleBrickCollision();
        handleRacketCollision();
        updateHighScore();
        checkLevelCompletion();
        updateBonuses();
        handleInput();
    }
}

void GameController::handleBallMovement() {
    if (multiActive) {  // Si bonus Interruption
        for (auto& b : balls) b.move();
        return;
    }
    if (!ballStuck) {
        ball.move();

    } else {   // Si bonus Attraper
        ball.setX(racket.getX() + racket.getWidth() / 2);
        ball.setY(racket.getY() - ballSize - 1.0f);

        catchTimer += frameTime;
        if (catchTimer > 2.0f) { // Relâchement automatique
            ballStuck = false;
            ball.setDY(-ballSpeed);
        }
    }
    balls[0] = ball;
}

void GameController::recoverBallSpeed() {
    float actualSpeed = ball.getSpeed();
    if (actualSpeed < ballSpeed) {
        float newSpeed = actualSpeed + recovPerSec * frameTime;  // Retour progressif
        if (newSpeed > ballSpeed) newSpeed = ballSpeed;
        ball.setSpeed(newSpeed);
    }
}

void GameController::handleBallSpeed() {
    if (!slowActive) return;

    recoverBallSpeed();
    balls[0] = ball;
    if (ball.getSpeed() >= ballSpeed) slowActive = false;
}

void GameController::cleanBalls() {
    balls.erase(std::remove_if(balls.begin(), balls.end(),
            [](const Ball& b){ return b.getY() > windowHeight; }),
            balls.end());
}

void GameController::checkBallOutOfScreen() {
    if (multiActive) {   // Si bonus Interruption
        cleanBalls();

        if (balls.empty()) {
            state.lives--;
            if (state.lives == 0) state.gameOver = true;
            else {
                ball.reset();
                balls.clear(); 
                balls.emplace_back(ball);
            }
            multiActive = false;

        } else if (balls.size() == 1) {
            // Retour en mode simple automatiquement
            ball = balls[0];
            balls.clear(); 
            balls.emplace_back(ball);
            multiActive = false;
        }

    } else {
        if (ball.getY() > windowHeight) {
            state.lives--;
            if (state.lives == 0) state.gameOver = true;
            else {
                ball.reset();
                balls[0] = ball;
            }
        }
    }
}

void GameController::handleBallAngle(Ball& b) {
    // Distance entre la balle et le bord gauche de la raquette
    float distX = b.getX() - racket.getX();

    // Calculer l'angle de rebond α en degrés
    float alpha = 30 + 120 * (1 - (distX / racket.getWidth()));

    // Convertir alpha en radians
    float radians = alpha * PI / 180.0f;

    float speed = b.getSpeed();
    b.setDX(speed * std::cos(radians));
    b.setDY(-speed * std::sin(radians));
}

void GameController::updateLasers() {
    for (auto& laser : lasers)
        laser.update();
}

void GameController::checkLaserCollisions() {
    for (auto& laser : lasers) {
        // Ignore si laser inactif
        if (!laser.isActive()) continue;

        for (auto& brick : bricks) {
            if (!brick.isTouched() &&                
                laser.collidesWith(brick)) {      
                
                brick.hit(); 
                
                if (brick.isTouched())
                    destroyBrick(brick);

                // Désactiver le laser à la collision avec une brique
                laser.reset();
                break;
            }
        }
    }
}

void GameController::cleanLasers() {
    lasers.erase(std::remove_if(lasers.begin(), lasers.end(),
        [](const Laser& l) { return !l.isActive(); }), lasers.end());
}

bool GameController::checkBrickCollision(Ball& b, Brick& brick, int& score) {
    if (brick.isGold() || !brick.isTouched()) {
        // Détection de collision entre la balle et la brique
        if (b.getX() + ballSize > brick.getX() &&
            b.getX() - ballSize < brick.getX() + brickWidth &&
            b.getY() + ballSize > brick.getY() &&
            b.getY() - ballSize < brick.getY() + brickHeight) {

            return true;
        }
    }
    return false;
}

void GameController::handleBrickCollision() {
    if (multiActive) {
        for (auto& b : balls) {
            for (auto& brick : bricks) {
                if (checkBrickCollision(b, brick, state.score)) {
                    b.setDY(-b.getDY());

                    brick.hit();

                    if (brick.isTouched()) destroyBrick(brick);
                    break;
                }
            }
        }
    } else {
        for (auto& brick : bricks) {
            if (checkBrickCollision(ball, brick, state.score)) {
                ball.setDY(-ball.getDY());

                brick.hit();

                if (brick.isTouched()) destroyBrick(brick);
                break;
            }
        }
    }
}

bool GameController::checkRacketCollision(Ball& b) {
    if (b.getY() + ballSize >= racket.getY() &&
        b.getX() >= racket.getX() &&
        b.getX() <= racket.getX() + racket.getWidth()) {
        return true;
    }
    return false;
}

void GameController::handleRacketCollision() {
    if (multiActive) {
        for (auto& b : balls) {
            if (checkRacketCollision(b)) {
                handleBallAngle(b);
            }
        }
    } else {
        if (checkRacketCollision(ball)) {
            if (catchMode) { // Attrape la balle si Bonus
                if (!ballStuck) {
                    ballStuck = true;
                    catchTimer = 0.0f;
                }
            } else {
                handleBallAngle(ball);
            }
        }
    }
}

void GameController::checkLevelCompletion() {
    if (isAllBricksDestroyed()) {
        if (state.currentLevel < static_cast<int>(levelFilePaths.size()) - 1) {
            goNextLevel();  // Passe au prochain niveau automatiquement
        } else {
            state.win = true;
        }
    }
}

void GameController::updateBonuses() {
    for (auto& bonus : bonuses) {
        if (bonus.isActive()) {
            bonus.update();
            if (bonus.collidesWith(racket)) {
                applyBonus(bonus.getType());
                bonus.reset(); // Pour éviter les bugs d'état, on remet l’objet à un état neutre
            }
        }
    }
}

void GameController::keyDownEvent(ALLEGRO_EVENT& event) {
    switch (event.keyboard.keycode) {
        case ALLEGRO_KEY_ESCAPE:
            state.running = false;
            break;
        case ALLEGRO_KEY_R:
            highScore = 0;
            saveHighScore(highScore);
            break;
        case ALLEGRO_KEY_N:
            goNextLevel();
            break;
        case ALLEGRO_KEY_P:
            goPreviousLevel();
            break;
        case ALLEGRO_KEY_SPACE:
            if (state.beforeLevel) {
                state.beforeLevel = false;   // Quitter l'écran avant niveau
                loadLevel(levelFilePaths[state.currentLevel]);
                break;
            }
            pressBonus();
            break;
        default:
            if (state.gameOver || state.win) restartGame();
            break;
    }
}

void GameController::pressBonus() {
    if (laserMode) {   // Bonus Laser
        float racketMid = racket.getX() + racket.getWidth() / 2;
        lasers.emplace_back(racketMid, racket.getY());
    }

    if (ballStuck) {    // Bonus Attraper
        ballStuck = false;
        ball.setDY(-ballSpeed); // Relâche vers le haut
        balls[0] = ball;
    }
}

void GameController::handleInput() {
    ALLEGRO_KEYBOARD_STATE keyState;
    al_get_keyboard_state(&keyState);

    if (al_key_down(&keyState, ALLEGRO_KEY_Q) || 
        al_key_down(&keyState, ALLEGRO_KEY_A)) {
        racket.move(-racketStep);   // Déplacement vers la gauche

    } else if (al_key_down(&keyState, ALLEGRO_KEY_D) || 
                al_key_down(&keyState, ALLEGRO_KEY_P)) {
        racket.move(racketStep);    // Déplacement vers la droite
    }
}

void GameController::applyBonus(BonusType type) {
    // Annule le précédent seulement s’il est différent
    if (type != currentBonus) {
        cancelCurrentBonus();
        // Mise à jour nouveau bonus
        currentBonus = type;
    }

    // Applique "le nouveau" bonus
    activateBonus(type);
}

void GameController::activateBonus(BonusType type) {
    switch (type) {
        case BonusType::EXPAND: {
            float actualRacketWidth = racket.getWidth();
            racket.setWidth(actualRacketWidth + expandRacket);
            break; }
        case BonusType::LIFE:
            state.lives++;
            break;
        case BonusType::SLOW:
            slowActive = true;
            ball.setSpeed(ball.getSpeed() / 2);
            balls[0] = ball;
            break;
        case BonusType::LASER:
            laserMode = true;
            break;
        case BonusType::CATCH:
            catchMode = true;
            break;
        case BonusType::MULTI:
            multiBalls();
            break;
        case BonusType::NONE: break;
        default: break;
    }
}

void GameController::cancelCurrentBonus() {
    switch (currentBonus) {
        case BonusType::EXPAND:
            racket.setWidth(racketWidth);
            break;

        case BonusType::SLOW:
            slowActive = false;
            ball.setSpeed(ballSpeed);
            break;

        case BonusType::LASER:
            laserMode = false;
            lasers.clear();
            break;

        case BonusType::CATCH:
            catchMode = false;
            ballStuck = false;
            break;
        
        // Pour le bonus Interruption, l'annulation est gérée dans une autre méthode
        case BonusType::MULTI: break;
        case BonusType::LIFE: break;
        case BonusType::NONE: break;
        default: break;
    }
}

void GameController::multiBalls() {
    float actualSpeed  = ball.getSpeed();

    // Calcule l'angle de déplacement actuel
    float a0 = std::atan2(ball.getDY(), ball.getDX());

    // Calcule l'angle de déviation
    float da = multiAngleDeg * PI / 180.0f;

    Ball b0 = ball;

    // Deuxième balle avec déviation de +da par rapport à l'angle initial
    Ball b1 = ball; 
    b1.setDX(actualSpeed * std::cos(a0 + da)); 
    b1.setDY(actualSpeed * std::sin(a0 + da));

    // Troisième balle avec déviation de -da par rapport à l'angle initial
    Ball b2 = ball; 
    b2.setDX(actualSpeed * std::cos(a0 - da)); 
    b2.setDY(actualSpeed * std::sin(a0 - da));

    // Remplace le vecteur de balles par les 3 nouvelles balles
    balls.clear();
    balls.push_back(b0);
    balls.push_back(b1);
    balls.push_back(b2);

    multiActive = true;
}

void GameController::cleanup() {
    delete renderer;
    al_destroy_font(font);
    al_destroy_font(fontNumber);
    al_destroy_font(fontResult);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_display(display);
}

void GameController::run() {
    al_start_timer(timer);   // démarre le timer
    startScreen();

    ALLEGRO_EVENT event;

    while (state.running) {
        al_wait_for_event(queue, &event);

        // Quand la file est vide, on fait un rendu (pour éviter de redessiner trop souvent)
        if (al_is_event_queue_empty(queue)) {
            if (!state.gameOver && !state.win) {
                if (state.beforeLevel) {   // écran entre/avant niveaux
                    renderer->drawBeforeLevelScreen(state);
                } else { 
                    renderer->drawGame(balls, racket, bricks, state, highScore, bonuses, lasers);
                }
            } else {
                renderer->drawEndScreen(state);
            }
        }

        // Traiter l’événement
        processEvent(event);
    }
}