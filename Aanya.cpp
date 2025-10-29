#include "raylib.h"
#include "raymath.h"
#include "AanyaHeader.h"
#include "Food.h"

Aanya::Aanya():
    position{0, 0},
    velocity{0, 0},
    acceleration{8, 0},
	maxForce(0.035f),
	maxSpeed(3.0f),
    bigRadius(100.0f),
    smallRadius(20.0f),
    bigInterval(5.0f),
    smallInterval(5.0f),
    food(0),
    lastSwitch(GetTime()),
    isBig(true),
    alive(true),
    justEvolvedUp(false),
    justEvolvedDown(false),
    target({(float)(rand() % 1400), (float)(rand() % 900)}) {}

void Aanya::seek(Vector2 target) {
    Vector2 desired = Vector2Subtract(target, position);
    if (Vector2Length(desired) > 0.0f) {
        desired = Vector2Normalize(desired);
        desired = Vector2Scale(desired, maxSpeed);
    }

	Vector2 steer = Vector2Subtract(desired, velocity);
    steer = Vector2ClampValue(steer, 0.0f, maxForce);

	applyForce(steer);
}

void Aanya::applyForce(Vector2 force) {
	acceleration = Vector2Add(acceleration, force);
}

void Aanya::update() {
    double currentTime = GetTime();

    if (isBig && currentTime - lastSwitch >= bigInterval) {
        isBig = false;
        lastSwitch = currentTime;
    }
    else if (!isBig && currentTime - lastSwitch >= smallInterval) {
        isBig = true;
        lastSwitch = currentTime;
    }

    Vector2 desired = Vector2Subtract(target, position);
    float distance = Vector2Length(desired);
    if (distance < 5.0f) {
        target = {(float)(rand() % 1400), (float)(rand() % 900)};
    }
    else {
        seek(target);
    }

	velocity = Vector2Add(velocity, acceleration);
    velocity = Vector2ClampValue(velocity, 0.0f, maxSpeed);

    position = Vector2Add(position, velocity);

    acceleration = {0, 0};
}

float Aanya::getRadius() {
    if (isBig) {
        return bigRadius;
    }
    else {
        return smallRadius;
    }
}

float Aanya::getSpeed() {
    return maxSpeed;
}

int Aanya::getFood() {
    return food;
}

void Aanya::evolve(float factor) {
    bigInterval *= factor;
    if (bigInterval < 1.0f) {
        bigInterval = 1.0f;
    }
    else if (bigInterval > 9.0f) {
        bigInterval = 9.0f;
    }

    smallInterval = 10.0f - bigInterval;
}

void Aanya::detect(Food foods[], int size) {
    for (int i = 0; i < size; i++) {
        if (!foods[i].eaten) {
            float distance = Vector2Distance(position, foods[i].position);
            if (distance <= getRadius()) {
                food++;
                foods[i].eaten = true;
            }
        }
    }
}

void Aanya::kill() {
    alive = false;
}

bool Aanya::isAlive() {
    return alive;
}