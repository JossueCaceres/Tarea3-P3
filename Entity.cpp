//
// Created by J on 27/01/2026.
//

#include "Entity.h"
#include <sstream>
#include <iomanip>

Entity::Entity(const std::string& name)
    : x(0.0), y(0.0), health(100.0), energy(100.0), level(1), name(name) {}

void Entity::move(double dx, double dy) {
    x += dx;
    y += dy;
}

void Entity::heal(double amount) {
    health += amount;
    if (health > 100.0) health = 100.0;
}

void Entity::damage(double amount) {
    health -= amount;
    if (health < 0.0) health = 0.0;
}

void Entity::reset() {
    x = 0.0;
    y = 0.0;
    health = 100.0;
    energy = 100.0;
    level = 1;
}

void Entity::addEnergy(double amount) {
    energy += amount;
    if (energy > 100.0) energy = 100.0;
}

void Entity::levelUp() {
    level++;
}

void Entity::printStatus() const {
    std::cout << "=== " << name << " ===" << std::endl;
    std::cout << "Posicion: (" << x << ", " << y << ")" << std::endl;
    std::cout << "Salud: " << health << std::endl;
    std::cout << "Energia: " << energy << std::endl;
    std::cout << "Nivel: " << level << std::endl;
}

std::string Entity::getStatusString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);
    oss << name << " [Pos:(" << x << "," << y << ") HP:" << health
        << " E:" << energy << " Lv:" << level << "]";
    return oss.str();
}
