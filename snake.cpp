#include <stdio.h>
#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

// Globalne varijable gdje cuvamo podatke o zmiji i ostalim objektima
const int width = 80;
const int height = 20;

// Koordinate glave zmije
int x, y;

int fruitCordX, fruitCordY;
int playerScore;
int snakeTailX[100], snakeTailY[100];
int snakeTailLen;

// Smjer kretanja zmije
enum snakesDirection {STOP = 0, LEFT, RIGHT, UP, DOWN};
snakesDirection sDir;

bool isGameOver;

// Funkcija za inicijalizaciju igre
void GameInit(){
    isGameOver = false;
    sDir = STOP;
    x = width / 2;
    y = height / 2;
    fruitCordX = rand() % width;
    fruitCordY = rand() % height;
    playerScore = 0;
}

// Funkcija za kreiranje ploce
void GameRender(string playerName){
    system("cls");

    for (int i = 0; i < width + 2; i++){
        cout << "-";
    }
    cout << endl;

    for (int i = 0; i < height; i++){
        for (int j = 0; j <= width; j++){
            if (j == 0 || j == width){
                cout << "|";
            }
            // Glava zmije
            if (i == y && j == x){
                cout << "O";
            }
            // Hrana
            else if (i == fruitCordY && j == fruitCordX){
                cout << "#";
            }
            else {
                bool prTail = false;
                for (int k = 0; k < snakeTailLen; k++){
                    if (snakeTailY[k] == i && snakeTailX[k] == j){
                        cout << "o";
                        prTail = true;
                    }
                }
                if (!prTail){
                    cout << " ";
                }
            }
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++){
        cout << "-";
    }
    cout << endl;

    cout << playerName << "s Score: " << playerScore << endl;
}

void updateGame(){
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    int prev2X, prev2Y;
    snakeTailX[0] = x;
    snakeTailY[0] = y;

    for (int i = 1; i < snakeTailLen; i++){
        prev2X = snakeTailX[i];
        prev2Y = snakeTailY[i];
        snakeTailX[i] = prevX;
        snakeTailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (sDir){
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
    }

    // Sudar sa zidom
    if (x >= width || x < 0 || y >= height || y < 0){
        isGameOver = true;
    }

    // Sudar sa repom
    for ( int i = 0; i < snakeTailLen; i++){
        if (snakeTailX[i] == x && snakeTailY[i] == y){
            isGameOver = true;
        }
    }

    if (x == fruitCordX && y == fruitCordY){
        playerScore++;
        fruitCordX = rand() % width;
        fruitCordY = rand() % height;
        snakeTailLen++;
    }
}

int setDifficulty(){
    int dfc, choice;
    cout << "\nODABERI TEZINU\n1: LAGANO\n2: SREDNJE TESKO\n3: TESKO "
            "\nU slucaju da nije pritinuta nijedna od navedenig tipki "
            "briti ce odabrana srednja tezina "
            "\nOdaberi tezinu: "; 

    cin >> choice;
    switch (choice){
    case '1':
        dfc = 50;
        break;
    case '2':
        dfc = 100;
        break;
    case '3':
        dfc = 150;
        break;
    default:
        dfc = 100;
    }

    return dfc;
}

void userInput(){
    // Provjera je li stisnuta neka tipka
    if (_kbhit()){
        switch (_getch()) {
        case 'a':
            sDir = LEFT;
            break;
        case 'd':
            sDir = RIGHT;
            break;
        case 'w':
            sDir = UP;
            break;
        case 's':
            sDir = DOWN;
            break;
        case 'x':
            isGameOver = true;
            break;
        }
    }
}

int main(){
    string playerName;
    cout << "Unesi svoje ime: ";
    cin >> playerName;
    int dfc = setDifficulty();

    GameInit();
    while (!isGameOver){
        GameRender(playerName);
        userInput();
        updateGame();
        // Cekanje s obzirom na odabranu tezinu
        Sleep(dfc);
    }

    return 0;
}