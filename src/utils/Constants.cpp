#include "Constants.hpp"
#include <allegro5/allegro_color.h>

const float windowWidth  = 700.0f;
const float windowHeight = 600.0f;

const float racketWidth  = 100.0f;
const float racketHeight = 10.0f;

const float ballSize   = 10.0f;
const float ballSpeed  = 7.0f;

const float brickWidth  = 50.0f;
const float brickHeight = 20.0f;
const float topSpace    = 100.0f;

const float fps = 60.0f;

const float PI = 3.14159265f;
const float frameTime = 1.0f / fps;
const float recovPerSec = 1.0f;

const float bonusSize  = 20.0f;
const float bonusSpeed = 3.0f;

const float laserSpeed     = 10.0f;
const float laserLength    = 40.0f;
const float laserThickness = 10.0f;

const char* highScoreFilePath = "../highscore.txt";
const char* fontPath = "../fonts/font.ttf";
const char* fontResultPath = "../fonts/fontResult.ttf";
const char* FontNumberPath = "../fonts/fontNumber.ttf";

const float multiAngleDeg = 20.0f;

const float racketStep = 10.0f;
const float expandRacket = 25.0f;

const ALLEGRO_COLOR COLOR_RED     = al_map_rgb(255, 0, 0);
const ALLEGRO_COLOR COLOR_GREY    = al_map_rgb(200, 200, 200);
const ALLEGRO_COLOR COLOR_GREEN   = al_map_rgb(0, 255, 0);
const ALLEGRO_COLOR COLOR_YELLOW  = al_map_rgb(255, 255, 0);
const ALLEGRO_COLOR COLOR_BLACK   = al_map_rgb(0, 0, 0);
const ALLEGRO_COLOR COLOR_BLUE    = al_map_rgb(0, 0, 255);
const ALLEGRO_COLOR COLOR_ORANGE  = al_map_rgb(255, 165, 0);
const ALLEGRO_COLOR COLOR_CYAN    = al_map_rgb(0, 255, 255);
const ALLEGRO_COLOR COLOR_MAGENTA = al_map_rgb(255, 0, 255);
const ALLEGRO_COLOR COLOR_WHITE   = al_map_rgb(255, 255, 255);
const ALLEGRO_COLOR COLOR_SILVER  = al_map_rgb(192, 192, 192);
const ALLEGRO_COLOR COLOR_GOLD    = al_map_rgb(255, 215, 0);
const ALLEGRO_COLOR BACKGROUND    = al_map_rgb(100, 100, 100);

const std::vector<ALLEGRO_COLOR> colors = {
    COLOR_WHITE, COLOR_ORANGE, COLOR_CYAN, COLOR_GREEN,
    COLOR_RED, COLOR_BLUE, COLOR_MAGENTA, COLOR_YELLOW
};

const std::vector<int> colorsPoints = {
    50, 60, 70, 80, 90, 100, 110, 120
};

const int silverPoint = 200;
const int goldPoint = 0;
const int bonusPoint = 50;


const std::vector<std::string> levelFilePaths = {
    "../levels/level1.txt", 
    "../levels/level2.txt",
    "../levels/level3.txt", 
    "../levels/level4.txt", 
    "../levels/level5.txt",
    "../levels/level6.txt",
    "../levels/level7.txt",
    "../levels/level8.txt",
    "../levels/level9.txt",
    "../levels/level10.txt",
    "../levels/level11.txt"
};
