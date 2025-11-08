#ifndef GAMECONTROLLER_HPP
#define GAMECONTROLLER_HPP

#include "../model/GameObject.hpp"
#include "../model/GameState.hpp"
#include "../view/GameRenderer.hpp"
#include "../utils/Constants.hpp"

#include <vector>
#include <string>
#include <fstream>
#include <cctype>
#include <cmath>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>


/* Classe chargée de gérer la boucle principale, l'état et les objets du jeu */
class GameController {
private:
    // Fenètre du jeu 
    ALLEGRO_DISPLAY* display = nullptr;
    // Timer du jeu
    ALLEGRO_TIMER* timer = nullptr;
    // File d'événements du jeu
    ALLEGRO_EVENT_QUEUE* queue = nullptr;

    // Les différents polices d'écriture
    ALLEGRO_FONT* font = nullptr; 
    ALLEGRO_FONT* fontResult = nullptr;
    ALLEGRO_FONT* fontNumber = nullptr;

    // Les objets du jeu
    Ball ball;  // La balle principal
    Racket racket;
    std::vector<Ball> balls;
    std::vector<Brick> bricks;

    // État du jeu
    GameState state;

    // Affichage
    GameRenderer* renderer = nullptr;

    int highScore = 0;
    bool gameStarted = false;

    // Contient toutes les capsules bonus qui chutent
    std::vector<Bonus> bonuses;
    BonusType activeBonus = BonusType::NONE; 
    BonusType currentBonus = BonusType::NONE;

    // Bonus rallentissement
    bool slowActive = false;

    // Bonus attraper
    bool catchMode = false;
    bool ballStuck = false;
    float catchTimer = 0.0f;

    // Bonus Laser
    std::vector<Laser> lasers;
    bool laserMode = false;

    // Bonus Interruption
    bool multiActive = false;  // vrai si plus d'une balle en jeu

    void initAllegro();
    void loadFonts(); 

    int loadHighScore();
    void saveHighScore(int score);
    void updateHighScore();

    // Affiche l'écran de démarrage et attend que l'utilisateur commence le jeu
    void startScreen();
    
    // Charge les briques depuis un fichier texte
    void loadLevel(const std::string& filename);
    void addBrick(int col, int row,
                    ALLEGRO_COLOR color, int points,
                    BrickType type, BonusType bonus = BonusType::NONE);

    // Vide/réinitialise les objets avant chaque niveau
    void newLevelClear();

    void goPreviousLevel();
    void goNextLevel();
    void restartGame();

    // Applique les conséquences de la destruction d'une brique
    void destroyBrick(Brick& brick);
    // Renvoie vrai si toutes les briques d'un niveau sont détruites
    bool isAllBricksDestroyed();

    // Traite un événement
    void processEvent(ALLEGRO_EVENT& event); 
    // Mise à jour à chaque tick
    void timerEvent();

    void handleBallMovement();
    // Rétablit la vitesse de la balle
    void recoverBallSpeed();
    void handleBallSpeed();
    // Retire les balles tombées
    void cleanBalls();
    // Vérifie si la balle est tombée
    void checkBallOutOfScreen();
    void handleBallAngle(Ball& b); 

    // Déplace les lasers
    void updateLasers();
    // Vérifie collisions lasers avec les briques
    void checkLaserCollisions();
    // Retire lasers inutiles
    void cleanLasers();

    // Vérifie la collision entre balle/briques et renvoie le bonus de la brique s'il y en a
    bool checkBrickCollision(Ball& b, Brick& brick, int& score);
    // Gère la collision entre balle/briques
    void handleBrickCollision();

    // Vérifie la collision balle/raquette
    bool checkRacketCollision(Ball& b);
    // Gère collision balle/raquette
    void handleRacketCollision();

    void checkLevelCompletion();

    // Met à jour les positions des bonus et applique leur effet s'ils touchent la raquette
    void updateBonuses();

    // Evenements liés aux touches
    void keyDownEvent(ALLEGRO_EVENT& event);
    // Pour les bonus activable manuellement
    void pressBonus();
    // Gère les déplacements clavier
    void handleInput();

    void applyBonus(BonusType type);
    void activateBonus(BonusType type);
    void cancelCurrentBonus();

    // Crée 3 balles à partir de la direction actuelle
    void multiBalls();

    // Libère les ressources
    void cleanup();

public:
    GameController();
    ~GameController();
    // Lance le jeu
    void run();
};

#endif