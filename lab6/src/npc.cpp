#include "../include/npc.h"
#include "../include/visitor.h"
#include <cmath>

// Реализация базового класса NPC
NPC::NPC(double x, double y, const std::string& name) : x(x), y(y), name(name) {}

double NPC::distanceTo(const NPC& other) const {
    return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
}

void NPC::save(std::ostream& os) const {
    os << getType() << " " << x << " " << y << " " << name;
}

// Реализация Dragon
Dragon::Dragon(double x, double y, const std::string& name) : NPC(x, y, name) {}

std::string Dragon::getType() const { return "Dragon"; }

void Dragon::accept(Visitor& visitor) {
    // Дракон атакует в visit других NPC
}

// Реализация Bull
Bull::Bull(double x, double y, const std::string& name) : NPC(x, y, name) {}

std::string Bull::getType() const { return "Bull"; }

void Bull::accept(Visitor& visitor) {
    // Бык атакует в visit других NPC  
}

// Реализация Toad
Toad::Toad(double x, double y, const std::string& name) : NPC(x, y, name) {}

std::string Toad::getType() const { return "Toad"; }

void Toad::accept(Visitor& visitor) {
    // Жаба атакует в visit других NPC
}