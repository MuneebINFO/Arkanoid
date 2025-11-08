#pragma once

/* État global du jeu */
struct GameState {
    int score = 0;
    int lives = 3;
    int currentLevel = 0;
    bool running = true;
    bool gameOver = false;
    bool win = false;
    // Pour l'écran d’attente avant/entre niveaux
    bool beforeLevel = true;

    // Réinitialise l'état du jeu
    void reset() {
        score = 0;
        lives = 3;
        currentLevel = 0;
        running = true;
        gameOver = false;
        win = false;
        beforeLevel = true;
    }
};