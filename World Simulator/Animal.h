#pragma once



class Animal : public Organism {
public:
    Animal(char symbol, int power, int initiative, int x, int y, World& world) 
        : Organism(symbol, power, initiative, x, y, world) {}
    

    virtual Animal* createInstance(int x, int y, World& world) = 0;
    
    virtual bool defended(Organism* other) = 0;
    
    virtual void action() override {
        if (moved) {
            return;
        }
        if (age == 5) {
            canReproduce = true;
        }

        int moveX = rand() % 3 - 1;
        int moveY = rand() % 3 - 1;

        int newX = x + moveX;
        int newY = y + moveY;
        
        if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight()- 1) {
            if (world.checkOrganism(newX, newY) != nullptr) {
            	checkCollision(newX, newY);
            }
            else {
                world.removeOrganism(x, y);
                x = newX;
                y = newY;
                world.addOrganism(this, x, y);
            }
        }
        moved = true;

    }

    virtual void collision(Organism* other) override {
        int newX = other->getX();
        int newY = other->getY();
        if (power > other->getPower()) {
            string message = string(1,other->getSymbol()) + " has been killed by: " + symbol + " X:  " + to_string(x) + " Y:  " + to_string(y);
            world.addMessage(message);
            world.removeOrganism(newX, newY);
            world.addOrganism(this, newX, newY);
            world.removeOrganism(x, y);
		}
		else {
            string message = string(1,symbol) + " has been killed by: " + other->getSymbol() + " X: " + to_string(x) + " Y: " + to_string(y);
            world.addMessage(message);
            world.removeOrganism(x, y);
		}
    }

    virtual void checkCollision(int x, int y) override {
        Organism* other = world.checkOrganism(x, y);
        if (other != nullptr) {
            if (other->getSymbol() == symbol) {
                if (canReproduce) {
                    reproduce();
                }
            }
            else {
                if (!other->defended(this)) {
                    collision(other);
                }
            }
        }
    }
    
    virtual void reproduce() {
        bool ifposs = true;
		int moveX = rand() % 3 - 1;
		int moveY = rand() % 3 - 1;

		int newX = x + moveX;
		int newY = y + moveY;

		if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight() - 1) {
            for (int i = -1; i < 2; i++) {
				for (int j = -1; j < 2; j++) {
                    if (world.checkOrganism(x + i, y + j) != nullptr) {
                        ifposs = false;
                    }
                    else {
                        ifposs = true;
                        break;
                    }
                }
			}
            while (world.checkOrganism(newX, newY) != nullptr && ifposs) {
				moveX = rand() % 3 - 1;
				moveY = rand() % 3 - 1;
				newX = x + moveX;
				newY = y + moveY;
			}
            if (ifposs) {
                world.addOrganism(this->createInstance(newX, newY, world), newX, newY);
                string message = string(1,symbol) + " has reproduced. X: " + to_string(x) + " Y: " + to_string(y);
                world.addMessage(message);
            }
		}
	}
};


class Wilk : public Animal {
public:
    Wilk(int x, int y, World& world)
        : Animal('W', 9, 5, x, y, world) {}

    bool defended(Organism* other) override { return false; }
    Wilk* createInstance(int x, int y, World& world) {
		return new Wilk(x, y, world);
	}
};


class Owca : public Animal {
public:
    Owca(int x, int y, World& world)
        : Animal('O', 4, 4, x, y, world) {}
    
    bool defended(Organism* other) override { return false; }
    Owca* createInstance(int x, int y, World& world) {
        return new Owca(x, y, world);
    }
};


class Lis : public Animal {
public:
    Lis(int x, int y, World& world)
        : Animal('L', 3, 7, x, y, world) {}
    
    bool defended(Organism* other) override { return false; }
    Lis* createInstance(int x, int y, World& world) {
        return new Lis(x, y, world);
    }

    void action() override {
        if (moved) {
            return;
        }
        if (age == 5) {
            canReproduce = true;
        }


        bool ifposs = true;

        int moveX = rand() % 3 - 1;
        int moveY = rand() % 3 - 1;
        int newX = x + moveX;
        int newY = y + moveY;

        for (int i = -1; i < 2; i++) {
            for (int j = -1; j < 2; j++) {
                if (world.checkOrganism(x + i, y + j) != nullptr) {
                    ifposs = false;
                }
                else {
                    ifposs = true;
                    break;
                }
            }
        }
        while (world.checkOrganism(newX, newY) != nullptr && ifposs) {
            moveX = rand() % 3 - 1;
            moveY = rand() % 3 - 1;
            newX = x + moveX;
            newY = y + moveY;
        }


        if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight() - 1) {
            if (world.checkOrganism(newX, newY) != nullptr) {
                checkCollision(newX, newY);
            }
            else {
                world.removeOrganism(x, y);
                x = newX;
                y = newY;
                world.addOrganism(this, x, y);
            }
        }
        moved = true;

    }
};


class Zolw : public Animal {
public:
    Zolw(int x, int y, World& world)
        : Animal('Z', 2, 1, x, y, world) {}


    Zolw* createInstance(int x, int y, World& world) {
        return new Zolw(x, y, world);
    }

    bool defended(Organism* other) override {
        if (other->getPower() < 5) {
            return true;
        }
        else return false;
    }


    void action() override {
        if (rand() % 4 != 0) {
			return;
		}
        if (moved) {
            return;
        }
        if (age == 5) {
            canReproduce = true;
        }

        int moveX = rand() % 3 - 1;
        int moveY = rand() % 3 - 1;

        int newX = x + moveX;
        int newY = y + moveY;

        if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight() - 1) {
            if (world.checkOrganism(newX, newY) != nullptr) {
                checkCollision(newX, newY);
            }
            else {
                world.removeOrganism(x, y);
                x = newX;
                y = newY;
                world.addOrganism(this, x, y);
            }
        }
        moved = true;

    }
};


class Antylopa : public Animal {
public:
    Antylopa(int x, int y, World& world)
        : Animal('A', 4, 4, x, y, world) {}

    Antylopa* createInstance(int x, int y, World& world) {
        return new Antylopa(x, y, world);
    }



    bool defended(Organism* other) override {
        if (rand() % 2 == 0) {
            bool ifposs = true;

            int moveX = rand() % 5 - 2;
            int moveY = rand() % 5 - 2;
            int newX = x + moveX;
            int newY = y + moveY;

            for (int i = -2; i < 3; i++) {
                for (int j = -2; j < 3; j++) {
                    if (world.checkOrganism(x + i, y + j) != nullptr) {
                        ifposs = false;
                    }
                    else {
                        ifposs = true;
                        break;
                    }
                }
            }
            while (world.checkOrganism(newX, newY) != nullptr && ifposs) {
                moveX = rand() % 5 - 2;
                moveY = rand() % 5 - 2;
                newX = x + moveX;
                newY = y + moveY;
            }


            if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight() - 1) {
                world.removeOrganism(x, y);
                x = newX;
                y = newY;
                world.addOrganism(this, x, y);
            }
            moved = true;
            return true;
        }
        else { return false; }
    }

    virtual void action() override {
        if (moved) {
            return;
        }
        if (age == 5) {
            canReproduce = true;
        }

        int moveX = rand() % 5 - 2;
        int moveY = rand() % 5 - 2;

        int newX = x + moveX;
        int newY = y + moveY;

        if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight() - 1) {
            if (world.checkOrganism(newX, newY) != nullptr) {
                checkCollision(newX, newY);
            }
            else {
                world.removeOrganism(x, y);
                x = newX;
                y = newY;
                world.addOrganism(this, x, y);
            }
        }
        moved = true;

    }
};



class Czlowiek : public Animal {
private: 
    int velocity = 1;
    int starting_age = 0;
public:
    Czlowiek(int x, int y, World& world)
        : Animal('C', 5, 4, x, y, world) {}

    Czlowiek* createInstance(int x, int y, World& world) { return nullptr; }

    bool defended(Organism* other) override { return false; }

    

    void collision(Organism* other) override {
        int newX = other->getX();
        int newY = other->getY();
        if (power > other->getPower()) {
            string message = string(1, other->getSymbol()) + " has been killed by: " + symbol + " X:  " + to_string(x) + " Y:  " + to_string(y);
            world.addMessage(message);
            world.removeOrganism(newX, newY);
            world.addOrganism(this, newX, newY);
            world.removeOrganism(x, y);
        }
        else {
            string message = string(1, symbol) + " has been killed by: " + other->getSymbol() + " X: " + to_string(x) + " Y: " + to_string(y);
            world.addMessage(message);
            world.removeOrganism(x, y);
        }
    }

    void checkCollision(int x, int y) override {
        Organism* other = world.checkOrganism(x, y);
        if (other != nullptr) {
            if (!other->defended(this)) {
                collision(other);
            }
        }
    }


    void action() override {
        int newX;
        int newY;
        bool setNewPosition = false;


        if (moved)
            return;

        if (age - starting_age > 3 && age - starting_age <= 5) {
            if (rand() % 2 == 0) {
                velocity = 2;
            }
            else {
                velocity = 1;
            }
        }
        if (age - starting_age > 5) {
			velocity = 1;
		}

        gotoxy(0, world.getHeight() + 2);
        cout << "Press arrow key to move: ";

        int input = _getch();
        if (input == 'r') {
            velocity = 2;
            starting_age = age;
            world.addMessage("Human has activated superpower");
        }
        if (input == 224 || input == 0) {
            input = _getch();
            switch (input) {
            case 72:
                newX = x;
                newY = y - 1*velocity;
                setNewPosition = true;
                break;
            case 80:
                newX = x;
                newY = y + 1*velocity;
                setNewPosition = true;
                break;
            case 75:
                newX = x - 1*velocity;
                newY = y;
                setNewPosition = true;
                break;
            case 77:
                newX = x + 1*velocity;
                newY = y;
                setNewPosition = true;
                break;

            default:
                break;
            }
        }


        if (setNewPosition) {
            if (newX > 0 && newX < world.getWidth() - 1 && newY > 0 && newY < world.getHeight() - 1) {
                if (world.checkOrganism(newX, newY) != nullptr) {
                    checkCollision(newX, newY);
                }
                else {
                    world.removeOrganism(x, y);
                    x = newX;
                    y = newY;
                    world.addOrganism(this, x, y);
                }
            }
            moved = true;
        }
    }


};