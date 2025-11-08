#include "GameRenderer.hpp"

#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>

GameRenderer::GameRenderer(ALLEGRO_FONT* f, ALLEGRO_FONT* fr, ALLEGRO_FONT* fn)
    : font(f), fontResult(fr), fontNumber(fn) {}

void GameRenderer::clearScreen() {
    al_clear_to_color(COLOR_BLACK);
}

void GameRenderer::drawGame(const std::vector<Ball>& balls,
                            const Racket& racket,
                            const std::vector<Brick>& bricks,
                            const GameState& state,
                            int highScore,
                            const std::vector<Bonus>& bonuses,
                            const std::vector<Laser>& lasers) {

    clearScreen();

    drawBricks(bricks);
    drawRacket(racket);
    drawBalls(balls);
    drawBonuses(bonuses);
    drawLasers(lasers);
    drawStats(state, highScore);
    drawScorePopup();

    al_flip_display();
}

void GameRenderer::drawBricks(const std::vector<Brick>& bricks) {
    for (const auto& b : bricks) {
        if (!b.isTouched()) {
            b.draw();

            // Si la brique contient un bonus, on affiche la lettre dessus
            if (b.getBonusType() != BonusType::NONE) {
                al_draw_textf(fontNumber, COLOR_BLACK,
                    b.getX() + brickWidth / 2,
                    b.getY() + brickHeight / 2 - 15,
                    ALLEGRO_ALIGN_CENTER,
                    "%c", BonusTypeToChar(b.getBonusType())
                );
            }
        }
    }
}

void GameRenderer::drawRacket(const Racket& racket) {
    racket.draw();
}

void GameRenderer::drawBalls(const std::vector<Ball>& balls) {
    for (const auto& ball : balls) 
        ball.draw();
}

void GameRenderer::drawBonuses(const std::vector<Bonus>& bonuses) {
    for (const auto& bonus : bonuses)
        if (bonus.isActive()) {
            bonus.draw();
        }
}

void GameRenderer::drawLasers(const std::vector<Laser>& lasers) {
    for (const auto& laser : lasers)
        if (laser.isActive())
            laser.draw();
}

void GameRenderer::drawStats(const GameState& state, int highScore) {
    al_draw_textf(font, COLOR_RED, 10, 10, 0, "Score");
    al_draw_textf(fontNumber, COLOR_WHITE, 35, 40, 0, "%d", state.score);

    al_draw_textf(font, COLOR_RED, 300, 10, 0, "High Score");
    al_draw_textf(fontNumber, COLOR_WHITE, 350, 40, 0, "%d", highScore);

    al_draw_textf(font, COLOR_RED, 600, 10, 0, "Lives");
    al_draw_textf(fontNumber, COLOR_WHITE, 630, 40, 0, "%d", state.lives);
}


void GameRenderer::drawStartScreen() {
    clearScreen();
    al_draw_text(font, COLOR_ORANGE, windowWidth / 2, windowHeight / 2 - 100, ALLEGRO_ALIGN_CENTER, "Welcome to Arkanoid");
    al_draw_text(font, COLOR_WHITE, windowWidth / 2, windowHeight / 2 + 50, ALLEGRO_ALIGN_CENTER, "Press SPACE to Start");
    al_flip_display();
}

void GameRenderer::drawEndScreen(const GameState& state) {
    clearScreen();

    if (state.gameOver) {
        al_draw_text(fontResult, COLOR_RED, windowWidth / 2, windowHeight / 2 - 150, ALLEGRO_ALIGN_CENTER, "Game Over!");
    } else if (state.win) {
        al_draw_text(fontResult, COLOR_GREEN, windowWidth / 2, windowHeight / 2 - 150, ALLEGRO_ALIGN_CENTER, "You Win!");
    }

    al_draw_text(font, COLOR_WHITE, windowWidth / 2, windowHeight / 2 - 40, ALLEGRO_ALIGN_CENTER, "Score");
    al_draw_textf(fontNumber, COLOR_WHITE, windowWidth / 2, windowHeight / 2 + 10, ALLEGRO_ALIGN_CENTER, "%d", state.score);
    al_draw_text(font, COLOR_WHITE, windowWidth / 2, windowHeight / 2 + 50, ALLEGRO_ALIGN_CENTER, "Press Enter to restart");
    al_draw_text(font, COLOR_GREY, windowWidth / 2, windowHeight / 2 + 100, ALLEGRO_ALIGN_CENTER, "Press ESC to quit");

    al_flip_display();
}

void GameRenderer::loadScorePopup(int points, ALLEGRO_COLOR brickColor) {
    popupPoints = points;
    popupColor  = brickColor;  // même couleur que la brique détruite
    popupFrames = 30;
}

void GameRenderer::drawScorePopup() {
    if (popupFrames > 0 && popupPoints > 0) {
        al_draw_textf(fontNumber, popupColor, 100, 40, 0, "+%d", popupPoints);
        popupFrames--;
    }
}

void GameRenderer::drawBeforeLevelScreen(const GameState& state) {
    clearScreen();

    if (state.currentLevel != 0) {
        al_draw_text(fontResult, COLOR_GREEN,
        windowWidth / 2.0f, windowHeight / 2.0f - 120.0f,
        ALLEGRO_ALIGN_CENTER, "Level cleared!");
    }

    al_draw_textf(font, COLOR_WHITE,
        windowWidth / 2.0f, windowHeight / 2.0f - 40.0f,
        ALLEGRO_ALIGN_CENTER, "Level %d", state.currentLevel + 1);

    al_draw_text(font, COLOR_ORANGE,
        windowWidth / 2.0f, windowHeight / 2.0f + 20.0f,
        ALLEGRO_ALIGN_CENTER, "Press SPACE to start");

    al_flip_display();
}