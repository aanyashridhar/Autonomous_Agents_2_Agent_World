#include "raylib.h"
#include "raymath.h"
#include "Food.h"

class Aanya {
public:
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;
    Vector2 target; //random
    float maxForce;
    float maxSpeed;
    float bigRadius;
    float smallRadius;
    float bigInterval;
    float smallInterval;
    int food;
    double lastSwitch;
    bool isBig;
    float justEvolvedUp;
    float justEvolvedDown;
    bool alive;

    Aanya();

    void seek(Vector2 target);
    void applyForce(Vector2 force);
    void update();
    float getRadius();
    float getSpeed();
    int getFood();
    void evolve(float factor);
    void detect(Food foods[], int size);
    void kill();
    bool isAlive();
};