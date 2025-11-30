#include "../include/dungeon.h"
#include <iostream>
#include <sstream>

void Dungeon::addNPC(std::shared_ptr<NPC> npc) {
    if (npc->getX() >= 0 && npc->getX() <= 500 && npc->getY() >= 0 && npc->getY() <= 500) {
        npcs.push_back(npc);
    }
}

void Dungeon::addObserver(std::shared_ptr<Observer> observer) {
    observers.push_back(observer);
}

void Dungeon::printNPCs() const {
    std::cout << "Список NPC в подземелье:\n";
    for (const auto& npc : npcs) {
        std::cout << "Тип: " << npc->getType() 
                  << ", Имя: " << npc->getName() 
                  << ", Координаты: (" << npc->getX() << ", " << npc->getY() << ")\n";
    }
}

void Dungeon::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    for (const auto& npc : npcs) {
        npc->save(file);
        file << "\n";
    }
}

void Dungeon::loadFromFile(const std::string& filename) {
    npcs.clear();
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        auto npc = NPCFactory::loadFromStream(iss);
        if (npc) {
            npcs.push_back(npc);
        }
    }
}

void Dungeon::combat(double range) {
    Visitor visitor(range);
    for (auto& observer : observers) {
        visitor.addObserver(observer);
    }
    
    std::vector<std::shared_ptr<NPC>> survivors;
    
    for (size_t i = 0; i < npcs.size(); ++i) {
        bool killed = false;
        
        for (size_t j = 0; j < npcs.size(); ++j) {
            if (i != j && npcs[i]->distanceTo(*npcs[j]) <= range) {
                // NPC j атакует NPC i
                npcs[j]->accept(visitor);
                
                // Применяем правила взаимодействия
                if (auto dragon = dynamic_cast<Dragon*>(npcs[j].get())) {
                    visitor.visit(*dragon, *npcs[i]);
                    if (dynamic_cast<Bull*>(npcs[i].get())) {
                        killed = true;
                    }
                }
                else if (auto bull = dynamic_cast<Bull*>(npcs[j].get())) {
                    visitor.visit(*bull, *npcs[i]);
                    if (dynamic_cast<Toad*>(npcs[i].get())) {
                        killed = true;
                    }
                }
                else if (auto toad = dynamic_cast<Toad*>(npcs[j].get())) {
                    visitor.visit(*toad, *npcs[i]);
                    // Жабы никого не убивают
                }
                
                if (killed) break;
            }
        }
        
        if (!killed) {
            survivors.push_back(npcs[i]);
        }
    }
    
    npcs = survivors;
}