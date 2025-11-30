#ifndef FACTORY_H
#define FACTORY_H

#include "npc.h"
#include <memory>
#include <sstream>

// Factory для создания NPC
class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(const std::string& type, double x, double y, const std::string& name);
    static std::shared_ptr<NPC> loadFromStream(std::istream& is);
};

#endif