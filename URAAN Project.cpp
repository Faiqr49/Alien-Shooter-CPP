                                 // Code For UDAAN //

#include <iostream>
#include <string> // for t_string conversion
#include <chrono> // for adding a sleep timer
#include <thread> // for adding a sleep timer
#include <fstream> // For file handling
#include <windows.h>
#include "help.h"

using namespace std;

const string SAVE_FILE = "savegame.txt";
const string HIGH_SCORE_FILE = "highscores.txt";

// Function to save top scores
void saveScoreToFile(const string& status, int score) {
    const int MAX_SCORES = 5; // Maximum number of top scores to keep
    int scores[MAX_SCORES] = { 0 };
    string statuses[MAX_SCORES];
    int count = 0;

    ifstream fileIn(HIGH_SCORE_FILE);
    if (fileIn.is_open()) {
        string line;
        while (getline(fileIn, line) && count < MAX_SCORES) {
            size_t pos1 = line.find("Status: ");
            size_t pos2 = line.find(", Score: ");
            if (pos1 != string::npos && pos2 != string::npos) {
                statuses[count] = line.substr(pos1 + 8, pos2 - (pos1 + 8));
                scores[count] = stoi(line.substr(pos2 + 9));
                count++;
            }
        }
        fileIn.close();
    }

    if (count < MAX_SCORES) {
        statuses[count] = status;
        scores[count] = score;
        count++;
    }
    else {
        int minIndex = 0;
        for (int i = 1; i < count; i++) {
            if (scores[i] < scores[minIndex]) {
                minIndex = i;
            }
        }

        if (score > scores[minIndex]) {
            statuses[minIndex] = status;
            scores[minIndex] = score;
        }
    }

    // Sort the scores in descending order
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                int tempScore = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = tempScore;
                string tempStatus = statuses[j];
                statuses[j] = statuses[j + 1];
                statuses[j + 1] = tempStatus;
            }
        }
    }

    ofstream fileOut(HIGH_SCORE_FILE, ios::trunc);
    if (fileOut.is_open()) {
        for (int i = 0; i < count; i++) {
            fileOut << "Status: " << statuses[i] << ", Score: " << scores[i] << '\n';
        }
        fileOut.close();
    }
    else {
        cout << "Unable to open file to save score." << endl;
    }
}

void saveGameState(float initx, float inity, float initialx, float initialy,
    int numBullets, float bulletx[], float bullety[],
    int ROW_COUNT, int BLOCK_COUNT_PER_ROW, float blockX[][10], float blockY[][10],
    int score, int lives, const string& gameState) {
    ofstream file(SAVE_FILE, ios::trunc);
    if (file.is_open()) {
        file << initx << " " << inity << " " << initialx << " " << initialy << "\n";
        file << numBullets << "\n";
        for (int i = 0; i < numBullets; i++) {
            file << bulletx[i] << " " << bullety[i] << "\n";
        }
        file << ROW_COUNT << " " << BLOCK_COUNT_PER_ROW << "\n";
        for (int row = 0; row < ROW_COUNT; row++) {
            for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                file << blockX[row][col] << " " << blockY[row][col] << " ";
            }
            file << "\n";
        }
        file << score << " " << lives << " " << gameState << "\n";
        file.close();
    }
    else {
        cout << "Failed to save the game!" << endl;
    }
}

bool loadGameState(float& initx, float& inity, float& initialx, float& initialy,
    int& numBullets, float bulletx[], float bullety[],
    int ROW_COUNT, int BLOCK_COUNT_PER_ROW, float blockX[][10], float blockY[][10],
    int& score, int& lives, string& gameState) {
    ifstream file(SAVE_FILE);
    if (file.is_open()) {
        file >> initx >> inity >> initialx >> initialy;
        file >> numBullets;
        for (int i = 0; i < numBullets; i++) {
            file >> bulletx[i] >> bullety[i];
        }
        int rows, cols;
        file >> rows >> cols;
        if (rows != ROW_COUNT || cols != BLOCK_COUNT_PER_ROW) {
            file.close();
            return false;
        }
        for (int row = 0; row < rows; row++) {
            for (int col = 0; col < cols; col++) {
                file >> blockX[row][col] >> blockY[row][col];
            }
        }
        file >> score >> lives >> gameState;
        file.close();
        return true;
    }
    return false;
}

void printHighScores() {
    // Clear screen area
    myRect(250, 50, 1750, 900, 255, 255, 255);
    drawText(50, 750, 80, 255, 255, 255, "High Scores");
    drawText(20, 50, 930, 255, 255, 255, "Press 'B' to go back");

    // Read and print high scores
    ifstream fileIn(HIGH_SCORE_FILE);
    int yPos = 200;
    if (fileIn.is_open()) {
        string line;
        int rank = 1;
        while (getline(fileIn, line)) {
            drawText(20, 300, yPos, 255, 255, 255, (to_string(rank) + ". " + line).c_str());
            yPos += 100;
            rank++;
        }
        fileIn.close();
    }
    else {
        drawText(20, 300, 200, 255, 255, 255, "No Highscores Yet!");
    }
}

void startNewGame(float& initx, float& inity, float& initialx, float& initialy,
    int ROW_COUNT, int BLOCK_COUNT_PER_ROW, float blockX[][10], float blockY[][10]) {
    const int SCREEN_WIDTH = 1450;
    const int BLOCK_HEIGHT = 40;
    const int BLOCK_WIDTH = 40;

    // Reset positions
    initx = 120;
    inity = 200;
    initialx = 100;
    initialy = 200;

    for (int row = 0; row < ROW_COUNT; row++) {
        for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
            blockX[row][col] = SCREEN_WIDTH - (col * 50);
            blockY[row][col] = 100 + row * (BLOCK_HEIGHT + 20);
        }
    }

    drawText(20, 600, 20, 255, 255, 255, "ULTIMATE GAME");
    myRect(50, 90, 1500, 400, 0, 255, 0);
    myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
    myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);
}

// This function runs the main game logic
void runGame(bool loadSaved) {
    float initialx = 100;
    float initialy = 200;
    float initx = 120;
    float inity = 200;
    float bulletx[100];
    float bullety[100];
    int numBullets = 0;
    int whichKey;
    int score = 0;
    int lives = 3;
    bool paused = false;
    string gameState = "ongoing";

    const int SCREEN_WIDTH = 1450;
    const int SCREEN_HEIGHT = 700;
    const int BLOCK_WIDTH = 40;
    const int BLOCK_HEIGHT = 40;
    const int BLOCK_COUNT_PER_ROW = 10;
    const int ROW_COUNT = 5;

    float blockX[ROW_COUNT][10];
    float blockY[ROW_COUNT][10];

    bool gameLoaded = false;
    if (loadSaved) {
        // Attempt to load saved game
        gameLoaded = loadGameState(initx, inity, initialx, initialy, numBullets, bulletx, bullety,
            ROW_COUNT, BLOCK_COUNT_PER_ROW, blockX, blockY, score, lives, gameState);
    }

    if (!gameLoaded || gameState != "ongoing") {
        // If no ongoing saved game or loading not requested or invalid, start new game
        startNewGame(initx, inity, initialx, initialy, ROW_COUNT, BLOCK_COUNT_PER_ROW, blockX, blockY);
    }
    else {
        // If loaded successfully and ongoing
        drawText(20, 600, 20, 255, 255, 255, "ULTIMATE GAME");
        myRect(50, 90, 1500, 400, 0, 255, 0);
        myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
        myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);
    }

    while (true) {
        if (paused) {
            drawText(20, 200, 450, 255, 255, 0, "GAME PAUSED! PRESS ESC TO RESUME");
            while (true) {
                if (isKeyPressed(whichKey)) {
                    if (whichKey == 7) { // Esc key to resume
                        paused = false;
                        myRect(0, 450, 1100, 500, 0, 0, 0);
                        break;
                    }
                    if (whichKey == 10) { // S key to save
                        saveGameState(initx, inity, initialx, initialy, numBullets, bulletx, bullety,
                            ROW_COUNT, BLOCK_COUNT_PER_ROW, blockX, blockY, score, lives, gameState);
                        drawText(20, 200, 550, 255, 255, 0, "GAME SAVED!");
                        std::this_thread::sleep_for(std::chrono::milliseconds(500));
                        myRect(0, 550, 1100, 600, 0, 0, 0);
                    }
                }
            }
        }

        // Clear previous aliens
        for (int row = 0; row < ROW_COUNT; row++) {
            for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                if (blockX[row][col] != -1) {
                    myRect(blockX[row][col], blockY[row][col],
                        blockX[row][col] + BLOCK_WIDTH, blockY[row][col] + BLOCK_HEIGHT, 0, 0, 0);
                }
            }
        }

        // Move aliens left
        for (int row = 0; row < ROW_COUNT; row++) {
            for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                if (blockX[row][col] == -1) continue;
                blockX[row][col] -= 2;
                if (blockX[row][col] <= 60) {
                    lives--;
                    if (lives == 0) {
                        myRect(60, 100, 1490, 395, 0, 0, 0); // Black rectangle covering the area for text
                        drawText(20, 400, 160, 255, 255, 0, "GAME OVER!");
                        drawText(18, 350, 200, 255, 255, 0, ("FINAL SCORE: " + to_string(score)).c_str());
                        saveScoreToFile("Lost", score);
                        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
                        return;
                    }
                    myRect(0, 0, 1500, SCREEN_HEIGHT, 0, 0, 0);
                    drawText(30, 600, 250, 255, 255, 0, "LIFE LOST! Resetting...");
                    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

                    // Reset aliens
                    for (int row2 = 0; row2 < ROW_COUNT; row2++) {
                        for (int col2 = 0; col2 < BLOCK_COUNT_PER_ROW; col2++) {
                            if (blockX[row2][col2] != -1) {
                                blockX[row2][col2] = SCREEN_WIDTH - (col2 * 50);
                                blockY[row2][col2] = 100 + row2 * (BLOCK_HEIGHT + 20);
                            }
                        }
                    }
                    initx = 120;
                    inity = 200;
                    initialx = 100;
                    initialy = 200;
                    numBullets = 0;

                    drawText(20, 600, 20, 255, 255, 255, "ULTIMATE GAME");
                    myRect(50, 90, 1500, 400, 0, 255, 0);
                    myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
                    myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);

                    drawText(18, 20, 25, 255, 255, 255, ("LIVES: " + to_string(lives)).c_str());
                    drawText(18, 1200, 25, 255, 255, 255, "SCORE");
                    drawText(18, 1300, 25, 255, 255, 255, to_string(score).c_str());
                }
            }
        }

        // Draw updated aliens
        for (int row = 0; row < ROW_COUNT; row++) {
            for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                if (blockX[row][col] != -1) {
                    myRect(blockX[row][col], blockY[row][col], blockX[row][col] + BLOCK_WIDTH,
                        blockY[row][col] + BLOCK_HEIGHT, 255, 0, 0);
                }
            }
        }

        // Check collision between aliens and spaceship
        for (int row = 0; row < ROW_COUNT; row++) {
            for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                if (blockX[row][col] != -1) {
                    if (blockX[row][col] + BLOCK_WIDTH > initx &&
                        blockX[row][col] < initx + 70 &&
                        blockY[row][col] + BLOCK_HEIGHT > inity - 50 &&
                        blockY[row][col] < inity) {
                        lives--;
                        if (lives == 0) {
                            myRect(60, 100, 1490, 395, 0, 0, 0); // Black rectangle covering the area for text
                            drawText(20, 400, 160, 255, 255, 0, "GAME OVER!");
                            drawText(18, 350, 200, 255, 255, 0, ("FINAL SCORE: " + to_string(score)).c_str());
                            saveScoreToFile("Lost", score);
                            std::this_thread::sleep_for(std::chrono::milliseconds(3000));
                            return;
                        }
                        myRect(0, 0, 1500, SCREEN_HEIGHT, 0, 0, 0);
                        drawText(30, 600, 250, 255, 255, 0, "LIFE LOST! Resetting...");
                        std::this_thread::sleep_for(std::chrono::milliseconds(2000));

                        // Reset aliens
                        for (int row2 = 0; row2 < ROW_COUNT; row2++) {
                            for (int col2 = 0; col2 < BLOCK_COUNT_PER_ROW; col2++) {
                                if (blockX[row2][col2] != -1) {
                                    blockX[row2][col2] = SCREEN_WIDTH - (col2 * 50);
                                    blockY[row2][col2] = 100 + row2 * (BLOCK_HEIGHT + 20);
                                }
                            }
                        }
                        initx = 120;
                        inity = 200;
                        initialx = 100;
                        initialy = 200;
                        numBullets = 0;
                        drawText(20, 600, 20, 255, 255, 255, "ULTIMATE GAME");
                        myRect(50, 90, 1500, 400, 0, 255, 0);
                        myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
                        myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);

                        drawText(18, 20, 25, 255, 255, 255, ("LIVES: " + to_string(lives)).c_str());
                        drawText(18, 1200, 25, 255, 255, 255, "SCORE");
                        drawText(18, 1300, 25, 255, 255, 255, to_string(score).c_str());
                    }
                }
            }
        }

        drawText(18, 20, 25, 255, 255, 255, ("LIVES: " + to_string(lives)).c_str());
        drawText(18, 1200, 25, 255, 255, 255, "SCORE");
        drawText(18, 1300, 25, 255, 255, 255, to_string(score).c_str());

        // Handle bullets
        for (int i = 0; i < numBullets; i++) {
            myRect(bulletx[i], bullety[i], bulletx[i] + 10, bullety[i] + 5, 0, 0, 0);
            bulletx[i] += 4.9;
            myRect(bulletx[i], bullety[i], bulletx[i] + 10, bullety[i] + 2, 255, 255, 255);

            if (bulletx[i] + 15 > 1500) {
                myRect(bulletx[i], bullety[i], bulletx[i] + 10, bullety[i] + 5, 0, 0, 0);
                for (int j = i; j < numBullets - 1; j++) {
                    bulletx[j] = bulletx[j + 1];
                    bullety[j] = bullety[j + 1];
                }
                numBullets--;
                i--;
                continue;
            }

            // Check bullet collision with aliens
            for (int row = 0; row < ROW_COUNT; row++) {
                bool bulletRemoved = false;
                for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                    if (blockX[row][col] != -1) {
                        if (bulletx[i] + 10 > blockX[row][col] &&
                            bulletx[i] < blockX[row][col] + BLOCK_WIDTH &&
                            bullety[i] + 2 > blockY[row][col] &&
                            bullety[i] < blockY[row][col] + BLOCK_HEIGHT) {
                            myRect(bulletx[i], bullety[i], bulletx[i] + 10, bullety[i] + 5, 0, 0, 0);
                            myRect(blockX[row][col], blockY[row][col], blockX[row][col] + BLOCK_WIDTH,
                                blockY[row][col] + BLOCK_HEIGHT, 0, 0, 0);
                            blockX[row][col] = -1;
                            score += 10;
                            myRect(1300, 25, 1350, 60, 0, 0, 0);
                            drawText(18, 1300, 25, 255, 255, 255, to_string(score).c_str());

                            for (int j = i; j < numBullets - 1; j++) {
                                bulletx[j] = bulletx[j + 1];
                                bullety[j] = bullety[j + 1];
                            }
                            numBullets--;
                            i--;
                            bulletRemoved = true;
                            break;
                        }
                    }
                }
                if (bulletRemoved) break;
            }
        }

        // Check if all aliens are destroyed
        bool allAliensDestroyed = true;
        for (int row = 0; row < ROW_COUNT; row++) {
            for (int col = 0; col < BLOCK_COUNT_PER_ROW; col++) {
                if (blockX[row][col] != -1) {
                    allAliensDestroyed = false;
                    break;
                }
            }
            if (!allAliensDestroyed) break;
        }

        if (allAliensDestroyed) {
            drawText(20, 400, 160, 0, 255, 0, "YOU WON!");
            drawText(18, 350, 200, 255, 255, 0, ("FINAL SCORE: " + to_string(score)).c_str());
            saveScoreToFile("Won", score);
            std::this_thread::sleep_for(std::chrono::milliseconds(3000));
            return;
        }

        bool keyPressed = isKeyPressed(whichKey);
        if (keyPressed) {
            if (whichKey == 7) { // Esc = pause
                paused = true;
                continue;
            }
            if (whichKey == 10) { // S key = save
                saveGameState(initx, inity, initialx, initialy, numBullets, bulletx, bullety,
                    ROW_COUNT, BLOCK_COUNT_PER_ROW, blockX, blockY, score, lives, gameState);
                drawText(20, 200, 550, 255, 255, 0, "GAME SAVED!");
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                myRect(0, 550, 1100, 600, 0, 0, 0);
                continue;
            }
            if (whichKey == 3 && initialx + 10 + 90 <= 1500) { // Right arrow
                myRect(initialx, initialy, initialx + 50, initialy - 50, 0, 0, 0);
                myEllipse(initx, inity, initx + 70, inity - 50, 0, 0, 0);
                initialx += 7;
                initx += 7;
                myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
                myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);
            }
            if (whichKey == 1 && initialx - 7 >= 60) { // Left arrow
                myRect(initialx, initialy, initialx + 50, initialy - 50, 0, 0, 0);
                myEllipse(initx, inity, initx + 70, inity - 50, 0, 0, 0);
                initialx -= 7;
                initx -= 7;
                myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
                myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);
            }
            if (whichKey == 2 && initialy - 57 >= 90) { // Up arrow
                myRect(initialx, initialy, initialx + 50, initialy - 50, 0, 0, 0);
                myEllipse(initx, inity, initx + 70, inity - 50, 0, 0, 0);
                initialy -= 7;
                inity -= 7;
                myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
                myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);
            }
            if (whichKey == 4 && initialy + 7 <= 400) { // Down arrow
                myRect(initialx, initialy, initialx + 50, initialy - 50, 0, 0, 0);
                myEllipse(initx, inity, initx + 70, inity - 50, 0, 0, 0);
                initialy += 7;
                inity += 7;
                myEllipse(initx, inity, initx + 70, inity - 50, 255, 0, 0);
                myRect(initialx, initialy, initialx + 50, initialy - 50, 255, 0, 0);
            }
            if (whichKey == 8) { // Spacebar (fire)
                bulletx[numBullets] = initx + 71;
                bullety[numBullets] = inity - 25;
                numBullets++;
            }
        }
    }
}

int main() {
    int whichKey;
    // Menu Loop
    while (true) {
        // Draw the menu interface
        // Clear screen
        myRect(0, 0, 2000, 2000, 0, 0, 0);

        // Alien's face
        myRect(1500, 50, 1700, 250, 0, 255, 0);
        myEllipse(1530, 80, 1570, 120, 255, 255, 255, 0, 0, 0);
        myEllipse(1630, 80, 1670, 120, 255, 255, 255, 0, 0, 0);
        myRect(1550, 200, 1650, 210, 255, 0, 0);

        // Spaceship
        myEllipse(120, 120, 220, 180, 255, 255, 255, 50, 50, 255);
        myEllipse(180, 140, 210, 170, 255, 255, 0, 255, 165, 0);
        myLine(150, 110, 200, 130, 255, 255, 255);
        myLine(200, 130, 180, 160, 255, 255, 255);
        myLine(150, 110, 180, 160, 255, 255, 255);
        myLine(150, 190, 200, 170, 255, 255, 255);
        myLine(200, 170, 180, 160, 255, 255, 255);
        myLine(150, 190, 180, 160, 255, 255, 255);
        myRect(220, 150, 240, 160, 169, 169, 169, 105, 105, 105);
        myEllipse(240, 150, 250, 160, 169, 169, 169, 169, 169, 169);

        // Alien (bottom)
        myEllipse(1650, 850, 1700, 900, 0, 255, 0, 144, 238, 144);
        myEllipse(1660, 860, 1670, 880, 255, 255, 255, 0, 0, 0);
        myEllipse(1680, 860, 1690, 880, 255, 255, 255, 0, 0, 0);
        myRect(1665, 890, 1685, 895, 255, 0, 0, 139, 0, 0);
        myLine(1660, 850, 1650, 830, 0, 255, 0);
        myLine(1690, 850, 1700, 830, 0, 255, 0);
        myEllipse(1650, 825, 1660, 835, 0, 255, 0, 0, 255, 0);
        myEllipse(1700, 825, 1710, 835, 0, 255, 0, 0, 255, 0);
        myRect(1665, 900, 1685, 920, 0, 255, 0, 144, 238, 144);
        myLine(1660, 905, 1640, 915, 0, 255, 0);
        myLine(1690, 905, 1710, 915, 0, 255, 0);
        myLine(1670, 920, 1670, 940, 0, 255, 0);
        myLine(1680, 920, 1680, 940, 0, 255, 0);

        // Fighter Jet
        myEllipse(50, 850, 150, 900, 169, 169, 169, 192, 192, 192);
        myEllipse(80, 860, 110, 890, 255, 255, 0, 255, 165, 0);
        myLine(80, 900, 30, 870, 169, 169, 169);
        myLine(30, 870, 80, 850, 169, 169, 169);
        myLine(80, 900, 30, 930, 169, 169, 169);
        myLine(30, 930, 80, 850, 169, 169, 169);
        myLine(90, 850, 60, 830, 169, 169, 169);
        myLine(90, 850, 120, 830, 169, 169, 169);
        myRect(150, 865, 160, 885, 169, 169, 169, 105, 105, 105);
        myEllipse(30, 870, 50, 880, 255, 69, 0, 255, 140, 0);
        myLine(30, 870, 10, 875, 255, 140, 0);
        myLine(30, 880, 10, 875, 255, 140, 0);

        drawText(70, 600, 150, 255, 255, 0, "Welcome To");
        drawText(70, 780, 300, 255, 255, 0, "Uraan");

        myRect(780, 490, 1100, 550, 255, 255, 255);
        drawText(20, 790, 500, 255, 255, 0, "Press P to Play ");

        myRect(780, 590, 1200, 650, 255, 255, 255);
        drawText(20, 790, 600, 255, 255, 0, "Press C for Controls ");

        myRect(780, 690, 1240, 750, 255, 255, 255);
        drawText(20, 790, 700, 255, 255, 0, "Press H for Highscores ");

        myRect(780, 790, 1100, 850, 255, 255, 255);
        drawText(20, 790, 800, 255, 255, 0, "Press E to Exit ");

        std::this_thread::sleep_for(std::chrono::milliseconds(150));

        bool keyPressed = isKeyPressed(whichKey);

        if (keyPressed) {
            if (whichKey == 9) { // P = play
                bool goToMainMenu = false; // Flag to determine if we should return to the main menu
                while (!goToMainMenu) {
                    // Clear the screen and draw the menu
                    system("cls");
                    myRect(250, 50, 1750, 850, 255, 255, 255);
                    drawText(30, 300, 200, 255, 255, 255, "Press L to Load Saved Game");
                    drawText(30, 300, 350, 255, 255, 255, "Press N to Start New Game");
                    drawText(20, 50, 930, 255, 255, 255, "Press 'B' to go back ");

                    // Wait for the user to press a key
                    bool innerKeyPressed = false;
                    while (!innerKeyPressed) {
                        innerKeyPressed = isKeyPressed(whichKey);
                        if (innerKeyPressed) {
                            if (whichKey == 16) { // L = load game
                                // Load saved game if ongoing
                                system("cls");
                                runGame(true);
                                goToMainMenu = true; // Game is started, exit this loop
                                break;
                            }
                            else if (whichKey == 17) { // N = new game
                                // Start new game
                                system("cls");
                                runGame(false);
                                goToMainMenu = true; // Game is started, exit this loop
                                break;
                            }
                            else if (whichKey == 15) { // B = back to main menu
                                // Return to main menu
                                system("cls");
                                goToMainMenu = true; // Set flag to exit this loop
                                break;
                            }
                            else {
                                innerKeyPressed = false; // Invalid key, keep waiting
                            }
                        }
                    }
                }
                // After game ends or user returns to main menu, exit this block
            }


            if (whichKey == 11) { // E = exit
                system("cls");
                cout << "Game Exited";
                break;
            }

            if (whichKey == 12) { // H = Highscores
                system("cls");
                while (true) {
                    printHighScores();
                    bool innerKeyPressed = isKeyPressed(whichKey);
                    if (innerKeyPressed && whichKey == 15) { // B = 15 to go back
                        system("cls");
                        break;
                    }
                }
            }

            if (whichKey == 13) { // I = Instructions
                system("cls");
                myRect(250, 50, 1750, 900, 255, 255, 255);
                while (true) {
                    drawText(50, 750, 80, 255, 255, 255, "CONTROLS");
                    drawText(20, 280, 300, 255, 255, 255, "Press up arrow key to go up ");
                    drawText(20, 280, 400, 255, 255, 255, "Press down arrow key to go down ");
                    drawText(20, 280, 500, 255, 255, 255, "Press right arrow key to go forward ");
                    drawText(20, 280, 600, 255, 255, 255, "Press left arrow key to go backward ");
                    drawText(20, 280, 700, 255, 255, 255, "Press spacebar to fire a bullet ");
                    drawText(20, 50, 930, 255, 255, 255, "Press 'B' to go back ");

                    bool innerKeyPressed = isKeyPressed(whichKey);
                    if (innerKeyPressed && whichKey == 15) { // B to go back
                        system("cls");
                        break;
                    }
                }
            }
        }
    }

    return 0;
}

