#include "raylib.h"
#include "raymath.h"
#include "Food.h"
#include <vector>
#include <iostream>

class Ahana {
public:
    Vector2 position;
    Vector2 velocity;
    Vector2 acc;
    float maxForce;
    float fastSpeed;
    float slowSpeed;
    float detectRange;
    bool fastMode;
    int foodCount;
    double lastSwitch;
    double lastRandChange;
    float fastInterval;
    float slowInterval;
    float justEvolvedUp;
    float justEvolvedDown;
    bool alive;

    Ahana();

    void seek(Vector2 target);
    void detect(Food foods[], int size);
    void update(Food foods[], int size);
    void evolve(float factor);
    void draw() const;
    int getFood();
    float getSpeed();
    float getRadius();
    void kill();
    bool isAlive();
};