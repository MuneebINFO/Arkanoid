#include "GameObject.hpp"


// Ball
Ball::Ball(float startX, float startY, float speedX, float speedY)
    : GameObject(startX, startY), dx(speedX), dy(speedY) {
        setSpeed(ballSpeed);
}

float Ball::getSpeed() const {
    // Selon le théorème de Pythagore
    return std::sqrt(dx * dx + dy * dy);
}

void Ball::setSpeed(float s) {
    // Récupèrer l'angle en radians
    float angle = std::atan2(dy, dx);
    // Appliquer la nouvelle norme
    dx = s * std::cos(angle);
    dy = s * std::sin(angle);
}

void Ball::move() {
    x += dx;
    y += dy;

    // Rebond et clamp pour éviter de rester dans le mur
    if (x - ballSize <= 0 || x + ballSize >= windowWidth) {
        dx = -dx;
        x = std::clamp(x, ballSize, windowWidth - ballSize);
    }
    
    // Rebond et repositionnement juste sous le plafond
    if (y - ballSize <= 0) {
        dy = -dy;
        y = ballSize;
    }
}

void Ball::reset() {
    x = windowWidth / 2;
    y = windowHeight / 2;
}

void Ball::draw() const {
    al_draw_filled_circle(x, y, ballSize, COLOR_WHITE);
}



// Brick
Brick::Brick(float startX, float startY, bool t, ALLEGRO_COLOR c, int p, BrickType brickType, BonusType bonus)
    : GameObject(startX, startY), touched(t), color(c), point(p), type(brickType), bonusType(bonus) {
    hitsLeft = (type == BrickType::SILVER) ? 2 : 1;
}

void Brick::hit() {
    // Ignorer si la brique est GOLD
    if (type == BrickType::GOLD) return;

    hitsLeft--;
    if (hitsLeft <= 0) touched = true;
}

void Brick::draw() const {
    al_draw_filled_rectangle(x, y, x + brickWidth, y + brickHeight, color);

    // Ajouter un contour à la brique SILVER si touchée une fois
    if (type == BrickType::SILVER && hitsLeft == 1) {
        float outline = 3.0f;  // taille du coutour
        al_draw_rectangle(x, y, x + brickWidth, 
                        y + brickHeight, COLOR_WHITE, outline);
    }
}



// Racket
Racket::Racket(float startX, float startY)
    : GameObject(startX, startY), width(racketWidth) {}

void Racket::move(float dx) {
    x += dx;
    // Limite la raquette coté gauche de l'écran
    if (x < 0) x = 0;
    // Limite la raquette coté droit de l'écran
    if (x + width > windowWidth) x = windowWidth - width;
}

void Racket::mouseMove(float new_x) {
    x = new_x;
    if (x < 0) x = 0;
    if (x + width > windowWidth) x = windowWidth - width;
}

void Racket::reset() {
    x = windowWidth / 2 - width / 2;
    y = windowHeight - 30;
}

void Racket::draw() const {
    al_draw_filled_rectangle(x, y, x + width, 
                            y + racketHeight, COLOR_WHITE);
}



// Bonus
Bonus::Bonus(float startX, float startY, BonusType t)
    : GameObject(startX, startY), type(t), active(true) {}

void Bonus::update() {
    y += bonusSpeed;
    // Si la capsule sort de l'écran
    if (y > windowHeight) active = false;
}

bool Bonus::collidesWith(const Racket& racket) const {
    return active &&
           y + bonusSize / 2 >= racket.getY() &&
           x >= racket.getX() &&
           x <= racket.getX() + racket.getWidth();
}

void Bonus::reset() {
    active = false;
}

void Bonus::draw() const {
    ALLEGRO_COLOR color = BonusTypeToColor(type);
    al_draw_filled_circle(x, y, bonusSize, color);
}



// Laser
Laser::Laser(float startX, float startY) 
    : GameObject(startX, startY), active(true) {}

void Laser::update() {
    y -= laserSpeed;
    // S'il quitte l'écran
    if (y < 0) active = false;
}

bool Laser::collidesWith(const Brick& brick) const {
    return active && x >= brick.getX() &&
            x <= brick.getX() + brickWidth && 
            y >= brick.getY() && 
            y <= brick.getY() + brickHeight;
}

void Laser::reset() {
    active = false;
}

void Laser::draw() const {
    al_draw_line(x, y, x, y - laserLength, 
                COLOR_RED, laserThickness);
}



BonusType charToBonusType(char c) {
    switch (c) {
        case 'L': return BonusType::LASER;
        case 'E': return BonusType::EXPAND;
        case 'C': return BonusType::CATCH;
        case 'O': return BonusType::SLOW;
        case 'I': return BonusType::MULTI;
        case 'J': return BonusType::LIFE;
        default:  return BonusType::NONE;
    }
}

char BonusTypeToChar(BonusType type) {
    switch (type) {
        case BonusType::EXPAND: return 'E';
        case BonusType::LIFE:   return 'J';
        case BonusType::SLOW:   return 'O';
        case BonusType::LASER:  return 'L';
        case BonusType::CATCH:  return 'C';
        case BonusType::MULTI:  return 'I';
        case BonusType::NONE: return ' ';
        default: return '?';
    }
}

ALLEGRO_COLOR BonusTypeToColor(BonusType type) {
    switch (type) {
        case BonusType::LASER:  return COLOR_RED;
        case BonusType::EXPAND: return COLOR_BLUE;
        case BonusType::CATCH:  return COLOR_GREEN;
        case BonusType::SLOW:   return COLOR_ORANGE;
        case BonusType::MULTI:  return COLOR_CYAN;
        case BonusType::LIFE:   return COLOR_GREY;
        case BonusType::NONE: return COLOR_BLACK;
        default: return COLOR_BLACK; 
    }
}