//
// Created by J on 27/01/2026.
//

#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include <iostream>

class Entity {
private:
    double x, y;
    double health;
    double energy;
    int level;
    std::string name;

public:
    Entity(const std::string& name);

    void move(double dx, double dy);
    void heal(double amount);
    void damage(double amount);
    void reset();
    void addEnergy(double amount);
    void levelUp();

    double getX() const { return x; }
    double getY() const { return y; }
    double getHealth() const { return health; }
    double getEnergy() const { return energy; }
    int getLevel() const { return level; }
    std::string getName() const { return name; }

    void printStatus() const;
    std::string getStatusString() const;
};

#endif
