#include "raylib.h"
#include "raymath.h"
#include "Food.h"
#include "HybridHeader.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>

Hybrid::Hybrid():
    position{0,0},
    velocity{0, 0},
    acc{0, 0},
    maxForce{0.25f},
    fastSpeed{150.0f},
    slowSpeed{3.0f},
    bigRadius{100.0f},
    smallRadius(20.0f),
    fastMode{true},
    isBig(true),
    foodCount{0},
    lastSwitch{GetTime()},
    lastRandChange{GetTime()},
    bigFastInterval(5.0f),
    smallSlowInterval(5.0f),
    newBorn(false),
    justEvolvedUp(false),
    alive{true} {}

void Hybrid::seek(Vector2 target) {
    Vector2 desired = Vector2Subtract(target, position);
    if (Vector2Length(desired) > 0) {
        desired = Vector2Normalize(desired);
        float speed;
        if (fastMode) {
            speed = fastSpeed;
        } else {
            speed = slowSpeed;
        }
        desired = Vector2Scale(desired, speed);
        Vector2 steer = Vector2Subtract(desired, velocity);
        steer = Vector2ClampValue(steer, 0.0f, maxForce);
        acc = Vector2Add(acc, steer);
    }
}

void Hybrid::detect(Food foods[], int size) {
    for (int i = 0; i < size; i++) {
        if (foods[i].eaten) continue;
        float dist = Vector2Distance(position, foods[i].position);
        if (dist < getRadius() + 50.0f) {
            seek(foods[i].position);
            if (dist < 15.0f) {
                foods[i].eaten = true;
                foodCount++;
            }
        }

        float distance = Vector2Distance(position, foods[i].position);
        if (distance <= getRadius()) {
            foodCount++;
            foods[i].eaten = true;
        }
    }
}

void Hybrid::update(Food foods[], int size) {
    double now = GetTime();

    if (fastMode && now - lastSwitch >= bigFastInterval) {
        fastMode = false;
        isBig = false;
        lastSwitch = now;
    } else if (!fastMode && now - lastSwitch >= smallSlowInterval) {
        fastMode = true;
        isBig = true;
        lastSwitch = now;
    }

    bool found = false;

    for (int i = 0; i < size; i++) {
        if (!foods[i].eaten && Vector2Distance(position, foods[i].position) < detectRange) {
            seek(foods[i].position);
            found = true;
            break;
        }
    }

    if (!found) {
        Vector2 target = {(float)(rand() % 1400), (float)(rand() % 900)};
        seek(target);
    }

    velocity = Vector2Add(velocity, acc);
    if (fastMode) {
        velocity = Vector2ClampValue(velocity, 0.0f, fastSpeed);
    } else {
        velocity = Vector2ClampValue(velocity, 0.0f, slowSpeed);
    }

    position = Vector2Add(position, velocity);
    acc = {0, 0};
}

void Hybrid::evolve(float factor) {
    bigFastInterval *= factor;
    if (bigFastInterval < 1.0f) {
        bigFastInterval = 1.0f;
    }
    else if (bigFastInterval > 9.0f) {
        bigFastInterval = 9.0f;
    }

    smallSlowInterval = 10.0f - bigFastInterval;
}

int Hybrid::getFood() {
    return foodCount;
}

float Hybrid::getSpeed() {
    if (fastMode) {
        return fastSpeed;
    }
    else {
        return slowSpeed;
    }
}

float Hybrid::getRadius() {
    if (isBig) {
        return bigRadius;
    }
    else {
        return smallRadius;
    }
}

void Hybrid::kill() {
    alive = false;
}

void Hybrid::itsalive() {
    alive = true;
}

bool Hybrid::isAlive() {
    return alive;
}

bool Hybrid::wasJustBorn() {
    return newBorn;
}