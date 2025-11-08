#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <vector>
#include <string>
#include <allegro5/allegro_color.h>
#include <allegro5/allegro.h>

extern const float windowWidth;
extern const float windowHeight;

extern const float racketWidth;
extern const float racketHeight;

extern const float ballSize;
extern const float ballSpeed;

extern const float brickWidth;
extern const float brickHeight;
extern const float topSpace;

extern const float fps;
extern const float PI;
extern const float frameTime;
extern const float recovPerSec;   // Récupération pour le bonus Ralentissement

extern const float bonusSize;
extern const float bonusSpeed;

extern const float laserSpeed;
extern const float laserLength;
extern const float laserThickness;

extern const char* highScoreFilePath;
extern const char* fontPath;
extern const char* fontResultPath;
extern const char* FontNumberPath;

extern const float multiAngleDeg;  // écart angulaire entre les balles du bonus
extern const float racketStep;     // Pour le déplacement de la raquette
extern const float expandRacket;   // Pour l'agrandissement de la raquette en cas de bonus

extern const ALLEGRO_COLOR COLOR_RED;
extern const ALLEGRO_COLOR COLOR_GREY;
extern const ALLEGRO_COLOR COLOR_GREEN;
extern const ALLEGRO_COLOR COLOR_YELLOW;
extern const ALLEGRO_COLOR COLOR_BLACK;
extern const ALLEGRO_COLOR COLOR_BLUE;
extern const ALLEGRO_COLOR COLOR_ORANGE;
extern const ALLEGRO_COLOR COLOR_CYAN;
extern const ALLEGRO_COLOR COLOR_MAGENTA;
extern const ALLEGRO_COLOR COLOR_WHITE;
extern const ALLEGRO_COLOR COLOR_SILVER;
extern const ALLEGRO_COLOR COLOR_GOLD;

extern const std::vector<ALLEGRO_COLOR> colors;
extern const std::vector<int> colorsPoints;
extern const int silverPoint;
extern const int goldPoint;
extern const int bonusPoint;

extern const std::vector<std::string> levelFilePaths;

enum class BrickType { NORMAL, SILVER, GOLD, BONUS };
enum class BonusType { NONE, LASER, EXPAND, CATCH, SLOW, MULTI, LIFE };

#endif