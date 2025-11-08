#ifndef GAMERENDERER_HPP
#define GAMERENDERER_HPP

#include "../model/GameObject.hpp"
#include "../model/GameState.hpp"
#include "../utils/Constants.hpp"

#include <vector>
#include <allegro5/allegro_font.h>


/* Classe chargée de l'affichage du jeu */
class GameRenderer {
private:
    // Les différents polices d'écriture
    ALLEGRO_FONT* font;
    ALLEGRO_FONT* fontResult;
    ALLEGRO_FONT* fontNumber;

    // Pour l'affichage des points gagnés par brique
    int popupPoints;
    ALLEGRO_COLOR popupColor;
    int popupFrames;

    void clearScreen();
    void drawBricks(const std::vector<Brick>& bricks);
    void drawRacket(const Racket& racket);
    void drawBalls(const std::vector<Ball>& balls);
    void drawBonuses(const std::vector<Bonus>& bonuses);
    void drawLasers(const std::vector<Laser>& lasers);
    // Affiche l'état du jeu
    void drawStats(const GameState& state, int highScore);
    void drawScorePopup();

public:
    GameRenderer(ALLEGRO_FONT* font, ALLEGRO_FONT* fontResult, ALLEGRO_FONT* fontNumber);

    void drawGame(const std::vector<Ball>& balls, const Racket&, const std::vector<Brick>&, const GameState&, 
                    int highScore, const std::vector<Bonus>& bonuses, const std::vector<Laser>& lasers);
    
    void drawStartScreen();
    void drawEndScreen(const GameState& state);
    // Charge les données pour le Popup
    void loadScorePopup(int points, ALLEGRO_COLOR brickColor);
    void drawBeforeLevelScreen(const GameState& state);
    
};

#endif
