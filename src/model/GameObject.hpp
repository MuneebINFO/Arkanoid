#ifndef GAMEOBJECTS_HPP
#define GAMEOBJECTS_HPP

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include "../utils/Constants.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

/* Représente les objets du jeu visibles et interactifs du jeu */
class GameObject {
protected:
    float x, y;

public:
    GameObject(float startX, float startY) 
            : x(startX), y(startY) {}
    virtual ~GameObject() = default;

    // Dessine l'objet
    virtual void draw() const = 0;
    // Réinitialise des données de l'objet (position ou état)
    virtual void reset() = 0;

    float getX() const { return x; }
    float getY() const { return y; }
    void setX(float newX) { x = newX; }
    void setY(float newY) { y = newY; }
};


/* Représente la balle du jeu */
class Ball : public GameObject {
private:
    // Vitesse de la balle
    float dx, dy;

public:
    Ball(float startX, float startY, float speedX, float speedY);

    void draw() const override;
    void reset() override;

    // Déplacement de la balle
    void move();

    float getDX() const { return dx; }
    float getDY() const { return dy; }
    float getSpeed() const;

    void setDX(float newDX) { dx = newDX; }
    void setDY(float newDY) { dy = newDY; }
    void setSpeed(float s);
};


/* Représente la brique du jeu */
class Brick : public GameObject {
private:
    bool touched;
    ALLEGRO_COLOR color;
    int point;
    BrickType type;
    BonusType bonusType;
    // Nombre de fois où la brique doit être touchée pour être détruite
    int hitsLeft;

public:
    Brick(float startX, float startY, 
        bool t, ALLEGRO_COLOR c, int p, 
        BrickType brickType, BonusType bonus = BonusType::NONE);

    void draw() const override;
    // Rien pour le reset d'une brique
    void reset() override {}

    // Gére l'impact
    void hit();
    
    bool isTouched() const { return touched; }
    bool isGold() const { return type == BrickType::GOLD; }

    ALLEGRO_COLOR getColor() const { return color; }
    int getPoint() const { return point; }
    BrickType getType() const { return type; }
    BonusType getBonusType() const { return bonusType; }
    int getHitsLeft() const { return hitsLeft; }

    void setTouched(bool isTouched) { touched = isTouched; }
    void setColor(ALLEGRO_COLOR newColor) { color = newColor; }
    void setPoint(int newPoint) { point = newPoint; }
    void setBonusType(BonusType b) { bonusType = b; }
};


/* Représente la raquette du jeu */
class Racket : public GameObject {
private:
    float width;

public:
    Racket(float startX, float startY);

    void draw() const override;
    void reset() override;

    // Méthode pour déplacer la raquette (avec clavier)
    void move(float dx);
    // Méthode pour déplacer la raquette (avec souris)
    void mouseMove(float new_x);

    float getWidth() const { return width; }
    void setWidth(float w) { width = w; }
};


/* Représente une capsule bonus qui tombe */
class Bonus : public GameObject {
private:
    BonusType type;
    bool active;

public:
    Bonus(float startX, float startY, BonusType t);

    void draw() const override;
    void reset() override;

    // Met à jour la position (chute) et désactive si hors écran
    void update();                
    // Détection de la collision avec la raquette
    bool collidesWith(const Racket& racket) const;
               
    BonusType getType() const { return type; }
    bool isActive() const { return active; }   
};


/* Représente le bonus laser */
class Laser : public GameObject {
private:
    bool active;

public:
    Laser(float startX, float startY);

    void draw() const override;
    void reset() override;

    // Fait monter le laser
    void update();

    // Vérifie la collision avec une brique
    bool collidesWith(const Brick& brick) const;

    bool isActive() const { return active; }
};


// Convertit une lettre de niveau en type de bonus
BonusType charToBonusType(char c);
// Convertit un type de bonus en lettre
char BonusTypeToChar(BonusType type);
// Convertit un type de bonus en une couleur
ALLEGRO_COLOR BonusTypeToColor(BonusType type);


#endif