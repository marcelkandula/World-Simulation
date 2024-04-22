#pragma once


class Plant : public Organism {
public:
    Plant(char symbol, int power, int initiative, int x, int y, World& world) : Organism(symbol, power, initiative, x, y, world) {}

    virtual void action() {
        this->reproduce();
        this->ageIncrement();
    }
    virtual void checkCollision(int x, int y) {}
    virtual Plant* createInstance(int x, int y, World& world) = 0;

    virtual void reproduce() {
        if (rand() % 100 < 2) {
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

            if (ifposs) {
                world.addOrganism(this->createInstance(newX, newY, world), newX, newY);
                string message = string(1, symbol) + " has reproduced. X: " + to_string(x) + " Y: " + to_string(y);
                world.addMessage(message);
            }
        }

    }
    void collision(Organism* other) override {}
    bool defended(Organism* other) = 0;
};



class Trawa : public Plant {
public:
    Trawa(int x, int y, World& world)
        : Plant('T', 0, 0, x, y, world) {}

    void collision(Organism* other) override {}
    bool defended(Organism* other) override { return false; }
    Trawa* createInstance(int x, int y, World& world) {
        return new Trawa(x, y, world);
    }
};


class Mlecz : public Plant {
public:
    Mlecz(int x, int y, World& world)
        : Plant('M', 0, 0, x, y, world) {}

    void collision(Organism* other) override {}
    bool defended(Organism* other) override { return false; }
    Mlecz* createInstance(int x, int y, World& world) {
        return new Mlecz(x, y, world);
    }
    void action() {
        for (int i = 0; i < 3; i++) {
            this->reproduce();
        }
        this->ageIncrement();
    }

};


class Guarana : public Plant {
public:
    Guarana(int x, int y, World& world)
        : Plant('G', 0, 0, x, y, world) {}

    void collision(Organism* other) override {}
    bool defended(Organism* other) override  { 
        other->increasePower(3);
        return false; 
    }
    Guarana* createInstance(int x, int y, World& world) {
        return new Guarana(x, y, world);
    }

};



class WilczeJagody : public Plant {
public:
    WilczeJagody(int x, int y, World& world)
        : Plant('J', 99, 0, x, y, world) {}

    void collision(Organism* other) override {}
    bool defended(Organism* other) override { return false; }
    WilczeJagody* createInstance(int x, int y, World& world) {
        return new WilczeJagody(x, y, world);
    }
};



class BarszczSosnowskiego : public Plant {
public:
    BarszczSosnowskiego(int x, int y, World& world)
        : Plant('B', 10, 0, x, y, world) {}

    void action() override {
        for (int i = 0; i < 4; i++) {
			int x = this->x;
			int y = this->y;
			switch (i) {
			case 0:
				x++;
                y++;
				break;
			case 1:
				x--;
                y--;
				break;
			case 2:
				y++;
                x--;
				break;
			case 3:
				y--;
                x++;
				break;
			}
			if (world.checkOrganism(x, y) != nullptr) {
                world.removeOrganism(x, y);
			}
		}
        this->reproduce();
        this->ageIncrement();
    }
    void collision(Organism* other) override {}
    bool defended(Organism* other) override { return false; }

    BarszczSosnowskiego* createInstance(int x, int y, World& world) {
        return new BarszczSosnowskiego(x, y, world);
    }

};