#ifndef DUNGEON_H
#define DUNGEON_H

#include "npc.h"
#include "factory.h"
#include "observer.h"
#include "visitor.h"
#include <vector>
#include <memory>
#include <fstream>

// Класс для управления подземельем
class Dungeon {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<Observer>> observers;

public:
    void addNPC(std::shared_ptr<NPC> npc);
    void addObserver(std::shared_ptr<Observer> observer);
    void printNPCs() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void combat(double range);
    size_t getNPCCount() const { return npcs.size(); }
    const std::vector<std::shared_ptr<NPC>>& getNPCs() const { return npcs; }
};

#endif