#include "raylib.h"
#include "raymath.h"
#include "Food.h"
#include <vector>
#include <iostream>

class Hybrid {
public:
    Vector2 position;
    Vector2 velocity;
    Vector2 acc;
    float maxForce;
    float fastSpeed;
    float slowSpeed;
    float bigRadius;
    float smallRadius;
    float detectRange;
    bool fastMode;
    bool isBig;
    int foodCount;
    double lastSwitch;
    double lastRandChange;
    float bigFastInterval;
    float smallSlowInterval;
    float justEvolvedUp;
    bool alive;
    bool newBorn;

    Hybrid();

    void seek(Vector2 target);
    void detect(Food foods[], int size);
    void update(Food foods[], int size);
    void evolve(float factor);
    void draw() const;
    int getFood();
    float getSpeed();
    float getRadius();
    void kill();
    void itsalive();
    bool isAlive();
    bool wasJustBorn();
};