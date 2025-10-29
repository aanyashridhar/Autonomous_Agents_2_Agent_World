#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <random>
#include "AanyaHeader.h"
#include "AhanaHeader.h"
#include "HybridHeader.h"
#include "Food.h"


using namespace std;

float evolution1[5] = {2, 1.5, 1, 0.5, 0};
float evolution2[4] = {2, 1.5, 0.5, 0};
float evolution3[3] = {2, 0.5, 0};
float evolution4[2] = {2, 0};
int simulation = 0;
int hybridsAlive = -1;
bool over = false;

int main(void)
{
    InitWindow(1400, 900, "World - Aanya vs. Ahana");
    SetTargetFPS(30);
    srand(time(NULL));

	Food foods[200];
	for (int i = 0; i < 200; i++) {
		int randx = 0 + (rand() % (1400 - 0 + 1));
		int randy = 0 + (rand() % (900 - 0 + 1));
		Food food = { {(float)randx, (float)randy}, false};
		foods[i] = food;
	}

    Ahana ahanas[5];
	for (int i = 0; i < 5; i++) {
		int randx = 0 + (rand() % (1400 - 0 + 1));
		int randy = 0 + (rand() % (900 - 0 + 1));
		ahanas[i] = Ahana();
        ahanas[i].position = {(float)randx, (float)randy};
	}

    Aanya aanyas[5];
	for (int i = 0; i < 5; i++) {
		int randx = 0 + (rand() % (1400 - 0 + 1));
		int randy = 0 + (rand() % (900 - 0 + 1));
		aanyas[i] = Aanya();
        aanyas[i].position = {(float)randx, (float)randy};
	}

    Hybrid hybrids[5];
    for (int i = 0; i < 5; i++) {
		hybrids[i] = Hybrid();
        hybrids[i].kill();
	}

    double lastUpdateTime = GetTime();
    double lastFlashReset = GetTime();

    std::string simulationText = "\n---Simulation #" + std::to_string(simulation + 1) + "---";
    std::cout << simulationText.c_str() << std::endl;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);
        
        double currentTime = GetTime();

        if (simulation == 4 && currentTime - lastUpdateTime >= 20.0) {
            over = true;
        }

        if (currentTime - lastFlashReset >= 1.5) {
            for (int i = 0; i < 5; i++) {
                aanyas[i].justEvolvedUp = false;
                aanyas[i].justEvolvedDown = false;
                ahanas[i].justEvolvedUp = false;
                ahanas[i].justEvolvedDown = false;
                hybrids[i].justEvolvedUp = false;
            }

            lastFlashReset += 1.5f;
        }

        if (simulation < 4 && currentTime - lastUpdateTime >= 20.0) {
            for (int i = 0; i < 200; i++) {
                int randx = 0 + (rand() % (1400 - 0 + 1));
                int randy = 0 + (rand() % (900 - 0 + 1));
                Food food = { {(float)randx, (float)randy}, false};
                foods[i] = food;
            }

            bool mutatedAanya[5] = {false, false, false, false, false};
            bool mutatedAhana[5] = {false, false, false, false, false};

            for (int i = 0; i < 5; i++) {
                if (!aanyas[i].isAlive()) {
                    continue;
                }

                int partner = -1;
                for (int j = 0; j < 5; j++) {
                    if (!ahanas[j].isAlive()) {
                        continue;
                    }
                    if (mutatedAhana[j]) {
                        continue;
                    }

                    float dist = Vector2Distance(aanyas[i].position, ahanas[j].position);
                    if (dist < 100.0f) {
                        partner = j;
                        break;
                    }
                }

                if (partner != -1 && hybridsAlive < 4) {
                    hybridsAlive++;
                    hybrids[hybridsAlive].itsalive();
                    hybrids[hybridsAlive].position = {(aanyas[i].position.x + ahanas[partner].position.x) / 2, (aanyas[i].position.y + ahanas[partner].position.y) / 2};
                    hybrids[hybridsAlive].newBorn = true;

                    aanyas[i].kill();
                    ahanas[partner].kill();

                    mutatedAanya[i] = true;
                    mutatedAhana[partner] = true;

                    std::cout << "RIP by MUTATION Ahana # " << partner << std::endl;
                    std::cout << "RIP by MUTATION Aanya # " << i << std::endl;
                }
            }
            
            int aanyaFood[5];
            int ahanaFood[5];
            int aanyaIndex[5];
            int ahanaIndex[5];

            for (int i = 0; i < sizeof(aanyas) / sizeof(aanyas[0]); i++) {
                if (!aanyas[i].isAlive()) {
                    aanyaFood[i] = -1;
                }
                else {
                    aanyaFood[i] = aanyas[i].getFood();
                }
                
                aanyaIndex[i] = i;
            }

            for (int i = 0; i < sizeof(ahanas) / sizeof(ahanas[0]); i++) {
                if (!ahanas[i].isAlive()) {
                    ahanaFood[i] = -1;
                }
                else {
                    ahanaFood[i] = ahanas[i].getFood();
                }

                ahanaIndex[i] = i;
            }

            std::sort(aanyaIndex, aanyaIndex + 5, [&](int l, int r) {
                if (!aanyas[l].isAlive() && aanyas[r].isAlive()) return false;
                if (aanyas[l].isAlive() && !aanyas[r].isAlive()) return true;
                return aanyas[l].getFood() < aanyas[r].getFood();
            });

            std::sort(ahanaIndex, ahanaIndex + 5, [&](int l, int r) {
                if (!ahanas[l].isAlive() && ahanas[r].isAlive()) return false;
                if (ahanas[l].isAlive() && !ahanas[r].isAlive()) return true;
                return ahanas[l].getFood() < ahanas[r].getFood();
            });

            int maxFood = -1;
            if (aanyaFood[0] >= ahanaFood[0]) {
                maxFood = aanyaFood[0];
            }
            else if (ahanaFood[0] > aanyaFood[0]) {
                maxFood = ahanaFood[0];
            }

            int sumFood = 0;
            int playersAlive = 0;
            double averageFood = 0.0f;
            for (int i = 0; i < sizeof(aanyas) / sizeof(aanyas[0]); i++) {
                if (aanyas[i].isAlive()) {
                    playersAlive++;
                    sumFood += aanyas[i].getFood();
                }
            }
            for (int i = 0; i < sizeof(ahanas) / sizeof(ahanas[0]); i++) {
                if (ahanas[i].isAlive()) {
                    playersAlive++;
                    sumFood += ahanas[i].getFood();
                }
            }
            if (playersAlive > 0) {
                averageFood = (double)sumFood / playersAlive;
            }

            for (int i = 0; i < sizeof(hybrids) / sizeof(hybrids[0]); i++) {
                if (hybrids[i].isAlive() && hybrids[i].getFood() > maxFood) {
                    hybrids[i].evolve(1.5f);
                    std::cout << "EVOLVE Hybrid # " << i << std::endl;

                    hybrids[i].justEvolvedUp = true;
                }
                if (hybrids[i].isAlive() && !hybrids[i].wasJustBorn() && playersAlive > 0 && averageFood > hybrids[i].getFood()) {
                    hybrids[i].kill();
                    std::cout << "RIP Hybrid # " << i << std::endl;
                }
                if (hybrids[i].wasJustBorn()) {
                    hybrids[i].newBorn = false;
                }
            }

            for (int a = 0; a < sizeof(aanyas) / sizeof(aanyas[0]); a++) {
                int i = aanyaIndex[a];

                if (aanyas[i].isAlive() && simulation == 0) {
                    if (a != 0) {
                        aanyas[i].evolve(evolution1[a]);
                        std::cout << "EVOLVE Aanya # " << i << std::endl;

                        if (evolution1[a] >= 1.0f) {
                            aanyas[i].justEvolvedUp = true;
                        }
                        else {
                            aanyas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        aanyas[i].kill();
                        std::cout << "RIP Aanya # " << i << std::endl;
                    }
                }
                else if (aanyas[i].isAlive() && simulation == 1) {
                    if (a != 0) {
                        aanyas[i].evolve(evolution2[a]);
                        std::cout << "EVOLVE Aanya # " << i << std::endl;

                        if (evolution2[a] >= 1.0f) {
                            aanyas[i].justEvolvedUp = true;
                        }
                        else {
                            aanyas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        aanyas[i].kill();
                        std::cout << "RIP Aanya # " << i << std::endl;
                    }
                }
                else if (aanyas[i].isAlive() && simulation == 2) {
                    if (a != 0) {
                        aanyas[i].evolve(evolution3[a]);
                        std::cout << "EVOLVE Aanya # " << i << std::endl;

                        if (evolution3[a] >= 1.0f) {
                            aanyas[i].justEvolvedUp = true;
                        }
                        else {
                            aanyas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        aanyas[i].kill();
                        std::cout << "RIP Aanya # " << i << std::endl;
                    }
                }
                else if (aanyas[i].isAlive() && simulation == 3) {
                    if (a != 0) {
                        aanyas[i].evolve(evolution4[a]);
                        std::cout << "EVOLVE Aanya # " << i << std::endl;

                        if (evolution4[a] >= 1.0f) {
                            aanyas[i].justEvolvedUp = true;
                        }
                        else {
                            aanyas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        aanyas[i].kill();
                        std::cout << "RIP Aanya # " << i << std::endl;
                    }
                }
            }

            for (int a = 0; a < sizeof(ahanas) / sizeof(ahanas[0]); a++) {
                int i = ahanaIndex[a];

                if (ahanas[i].isAlive() && simulation == 0) {
                    if (a != 0) {
                        ahanas[i].evolve(evolution1[a]);
                        std::cout << "EVOLVE Ahana # " << i << std::endl;

                        if (evolution1[a] >= 1.0f) {
                            ahanas[i].justEvolvedUp = true;
                        }
                        else {
                            ahanas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        ahanas[i].kill();
                        std::cout << "RIP Ahana # " << i << std::endl;
                    }
                }
                else if (ahanas[i].isAlive() && simulation == 1) {
                    if (a != 0) {
                        ahanas[i].evolve(evolution2[a]);
                        std::cout << "EVOLVE Ahana # " << i << std::endl;

                        if (evolution2[a] >= 1.0f) {
                            ahanas[i].justEvolvedUp = true;
                        }
                        else {
                            ahanas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        ahanas[i].kill();
                        std::cout << "RIP Ahana # " << i << std::endl;
                    }
                }
                else if (ahanas[i].isAlive() && simulation == 2) {
                    if (a != 0) {
                        ahanas[i].evolve(evolution3[a]);
                        std::cout << "EVOLVE Ahana # " << i << std::endl;

                        if (evolution3[a] >= 1.0f) {
                            ahanas[i].justEvolvedUp = true;
                        }
                        else {
                            ahanas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        ahanas[i].kill();
                        std::cout << "RIP Ahana # " << i << std::endl;
                    }
                }
                else if (ahanas[i].isAlive() && simulation == 3) {
                    if (a != 0) {
                        ahanas[i].evolve(evolution4[a]);
                        std::cout << "EVOLVE Ahana # " << i << std::endl;

                        if (evolution4[a] >= 1.0f) {
                            ahanas[i].justEvolvedUp = true;
                        }
                        else {
                            ahanas[i].justEvolvedDown = true;
                        }
                    }
                    else {
                        ahanas[i].kill();
                        std::cout << "RIP Ahana # " << i << std::endl;
                    }
                }
            }

            lastUpdateTime = currentTime;
            simulation++;

            std::string simulationText = "\n---Simulation #" + std::to_string(simulation + 1) + "---";
            std::cout << simulationText.c_str() << std::endl;

            for (int i = 0; i < 5; i++) {
                aanyas[i].food = 0;
                ahanas[i].foodCount = 0;
                hybrids[i].foodCount = 0;
            }
        }
        
        for (int i = 0; i < sizeof(ahanas) / sizeof(ahanas[0]); i++) {
            if (ahanas[i].isAlive()) {
                ahanas[i].detect(foods, sizeof(foods) / sizeof(foods[0]));
                ahanas[i].update(foods, sizeof(foods) / sizeof(foods[0]));
            }
        }

        for (int i = 0; i < sizeof(aanyas) / sizeof(aanyas[0]); i++) {
            if (aanyas[i].isAlive()) {
                aanyas[i].detect(foods, sizeof(foods) / sizeof(foods[0]));
                aanyas[i].update();
            }
        }

        for (int i = 0; i < sizeof(hybrids) / sizeof(hybrids[0]); i++) {
            if (hybrids[i].isAlive()) {
                hybrids[i].detect(foods, sizeof(foods) / sizeof(foods[0]));
                hybrids[i].update(foods, sizeof(foods) / sizeof(foods[0]));
            }
        }

        if (!over) {
            for (int i = 0; i < sizeof(foods) / sizeof(foods[0]); i++) {
                if (!foods[i].eaten) {
                    DrawCircleV(foods[i].position, 5.0f, YELLOW);
                }
            }
            
            for (int i = 0; i < sizeof(ahanas) / sizeof(ahanas[0]); i++) {
                if (ahanas[i].isAlive()) {
                    float ratio = (float)ahanas[i].getFood() / 40.0f;
                    unsigned char alpha = 50 + (unsigned char)(ratio * 205); 
                    if (alpha > 255) {
                        alpha = 255;
                    }
                    
                    Color color = (Color){ 0, 0, 255, alpha };

                    if (ahanas[i].justEvolvedUp) {
                        color = (Color){0, 255, 0, 255};
                    }
                    else if (ahanas[i].justEvolvedDown) {
                        color = (Color){0, 0, 0, 255};
                    }
                
                    DrawCircleV(ahanas[i].position, 10.0, color);
                    DrawCircleLines((int)ahanas[i].position.x, (int)ahanas[i].position.y, ahanas[i].getRadius(), Fade(color, 0.6f));

                    //std::cout << "Ahana # " << i << ": " << ahanas[i].getFood() << std::endl;
                }
            }

            for (int i = 0; i < sizeof(aanyas) / sizeof(aanyas[0]); i++) {
                if (aanyas[i].isAlive()) {
                    float ratio = (float)aanyas[i].getFood() / 40.0f;
                    unsigned char alpha = 50 + (unsigned char)(ratio * 205); 
                    if (alpha > 255) {
                        alpha = 255;
                    }

                    Color color = (Color){ 255, 0, 0, alpha };

                    if (aanyas[i].justEvolvedUp) {
                        color = (Color){0, 255, 0, 255};
                    }
                    else if (aanyas[i].justEvolvedDown) {
                        color = (Color){0, 0, 0, 255};
                    }

                    DrawCircleV(aanyas[i].position, 10.0, color);
                    DrawCircleLines((int)aanyas[i].position.x, (int)aanyas[i].position.y, aanyas[i].getRadius(), Fade(color, 0.6f));

                    //std::cout << "Aanya # " << i << ": " << aanyas[i].getFood() << std::endl;
                }
            }

            for (int i = 0; i < sizeof(hybrids) / sizeof(hybrids[0]); i++) {
                if (hybrids[i].isAlive()) {
                    float ratio = (float)hybrids[i].getFood() / 40.0f;
                    unsigned char alpha = 50 + (unsigned char)(ratio * 205); 
                    if (alpha > 255) {
                        alpha = 255;
                    }

                    Color color = (Color){ 255, 0, 255, alpha };

                    if (hybrids[i].justEvolvedUp) {
                        color = (Color){0, 255, 0, 255};
                    }

                    DrawCircleV(hybrids[i].position, 10.0, color);
                    DrawCircleLines((int)hybrids[i].position.x, (int)hybrids[i].position.y, hybrids[i].getRadius(), Fade(color, 0.6f));

                    //std::cout << "Hybrid # " << i << ": " << hybrids[i].getFood() << std::endl;
                }
            }
            
            std::string simulationText = "Simulation #" + std::to_string(simulation + 1);
            DrawText(simulationText.c_str(), 20, 20, 30, BLACK);
        }
        else {
            int textWidth = MeasureText("GAME OVER", 100);
            DrawText("GAME OVER", (1400 - textWidth) / 2, (900 - 100) / 2, 100, BLACK);
        }


        EndDrawing();
    }

    CloseWindow();

    return 0;
}