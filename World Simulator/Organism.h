#pragma once

class World;
class Plant;
class Animal;

class Organism {
protected:
    char symbol;
    int power;
    int initiative;
    int x;
    int y;
    int age = 0;
    bool moved = false;
    bool canReproduce = false;
    World& world;

public:
    Organism(char symbol, int power, int initiative, int x, int y, World& world)
        : symbol(symbol), power(power), initiative(initiative), x(x), y(y), world(world) {}

    virtual ~Organism() {}
    virtual void action() = 0;
    virtual void checkCollision(int x, int y) = 0;
    virtual void collision(Organism* other) = 0;
    virtual bool defended(Organism* other) = 0;

    char getSymbol() const {
        return symbol;
    }
    int getX() const {
        return x;
    }
    int getY() const {
        return y;
    }
    int getPower() const {
		return power;
	}
    int getInitiative() const {
        return initiative;
    }
    int getAge() const {
        return age;
    }
    void setMoved(bool moved) {
        this->moved = moved;
    }
    void increasePower(int power) {
		this->power += power;
	}
    void ageIncrement() {
		age++;
	}
};


