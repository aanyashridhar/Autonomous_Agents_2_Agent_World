#include "raylib.h"
#include "raymath.h"
#include "Food.h"
#include "AhanaHeader.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>

Ahana::Ahana():
    position{0,0},
    velocity{0, 0},
    acc{0, 0},
    maxForce{0.25f},
    fastSpeed{150.0f},
    slowSpeed{3.0f},
    detectRange{60.0f},
    fastMode{true},
    foodCount{0},
    lastSwitch{GetTime()},
    lastRandChange{GetTime()},
    fastInterval{5.0f},
    slowInterval{5.0f},
    justEvolvedUp(false),
    justEvolvedDown(false),
    alive{true} {}

void Ahana::seek(Vector2 target) {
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

void Ahana::detect(Food foods[], int size) {
    for (int i = 0; i < size; i++) {
        if (foods[i].eaten) continue;
        float dist = Vector2Distance(position, foods[i].position);
        if (dist < detectRange) {
            seek(foods[i].position);
            if (dist < 15.0f) {
                foods[i].eaten = true;
                foodCount++;
            }
        }
    }
}

void Ahana::update(Food foods[], int size) {
    double now = GetTime();
    double fastTime = (double)fastInterval;
    double slowTime = 10.0 - fastInterval;

    if (fastMode && now - lastSwitch >= fastTime) {
        fastMode = false;
        lastSwitch = now;
    } else if (!fastMode && now - lastSwitch >= slowTime) {
        fastMode = true;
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

void Ahana::evolve(float factor) {
    fastInterval *= factor;
    if (fastInterval < 1.0f) {
        fastInterval = 1.0f;
    }
    else if (fastInterval > 9.0f) {
        fastInterval = 9.0f;
    }

    slowInterval = 10.0f - fastInterval;
}

int Ahana::getFood() {
    return foodCount;
}

float Ahana::getSpeed() {
    if (fastMode) {
        return fastSpeed;
    }
    else {
        return slowSpeed;
    }
}

float Ahana::getRadius() {
    return detectRange;
}

void Ahana::kill() {
    alive = false;
}


bool Ahana::isAlive() {
    return alive;
}