#pragma once

#include "Organism.h"

using namespace std;

void gotoxy(int x, int y);

class World {

private:
    int height;
    int width;
    vector<vector<Organism*>> board;
    vector<Organism*> organisms;
    vector<string> actions;

public:
    World(int height, int width) : height(height), width(width), board(height, vector<Organism*>(width, nullptr)) {}

    ~World() {}

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    Organism* checkOrganism(int x, int y) const {
		if (x > 0 && x < width - 1 && y > 0 && y < height - 1) {
            return board[y][x];
		}

    }
    
    bool addOrganism(Organism* organism, int x, int y) {
        if (board[y][x] != nullptr) {
            return false;
        }
        else {
            board[y][x] = organism;
            return true;
        }
    }  

    void removeOrganism(int x, int y) {
        if (x > 0 && x < width && y > 0 && y < height)
            board[y][x] = nullptr;
    }

    void printWorld() {
        system("cls");
        printMessages();
        clearMessages();
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (board[y][x] != nullptr) {
                    gotoxy(x, y);
                    cout << board[y][x]->getSymbol();
                }
                else {
                    if (y == 0) {
                        if (x == 0) {
                            gotoxy(x, y);
                            cout << (char)201;
                        }
                        else if (x == width - 1) {
                            gotoxy(x, y);
                            cout << (char)187;
                        }
                        else {
                            gotoxy(x, y);
                            cout << (char)205;
                        }
                    }
                    else if (y == height - 1) {
                        if (x == 0) {
                            gotoxy(x, y);
                            cout << (char)200;
                        }
                        else if (x == width - 1) {
                            gotoxy(x, y);
                            cout << (char)188;
                        }
                        else {
                            gotoxy(x, y);
                            cout << (char)205;
                        }
                    }
                    else {
                        if (x == 0 || x == width - 1) {
                            gotoxy(x, y);
                            cout << (char)186;
                        }
                    }
                }
            }
            cout << endl;
        }
    }
    
    void makeTour() {
        
        printWorld();

        for (auto& row : board) {
            for (auto& organism : row) {
                if (organism != nullptr) {
                    organisms.push_back(organism);
                }
            }
        }


        sort(organisms.begin(), organisms.end(), [](Organism* a, Organism* b) {
            if (a->getInitiative() == b->getInitiative()) {
                return a->getAge() < b->getAge();
            }
            return a->getInitiative() > b->getInitiative();
            });


        for (const auto& organism : organisms){ 
            if (organism != nullptr) 
                organism->action();
        }

        for (auto& row : board) {
            for (auto& organism : row) {
                if (organism != nullptr) {
                    organism->setMoved(false);
                    organism->ageIncrement();
                }
            }
        }

    }

    void addMessage(string message) {
		actions.push_back(message);
	}
    void clearMessages() {
        actions.clear();
    }
	void printMessages() {
        gotoxy(width + 5, 0);
        cout << "Marcel Kandula 197677";
        for (int i = 0; i < actions.size()/2; i++) {
            gotoxy(width + 4, height + i);
            cout << actions[i];
        }
        for (int i = actions.size()/2; i < actions.size(); i++) {
            gotoxy(width + 50, height + i - actions.size()/2);
            cout << actions[i];
        }

	}

};
