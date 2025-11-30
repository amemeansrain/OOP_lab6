#include "../include/factory.h"
#include "../include/npc.h"

std::shared_ptr<NPC> NPCFactory::createNPC(const std::string& type, double x, double y, const std::string& name) {
    if (type == "Dragon") return std::make_shared<Dragon>(x, y, name);
    if (type == "Bull") return std::make_shared<Bull>(x, y, name);
    if (type == "Toad") return std::make_shared<Toad>(x, y, name);
    return nullptr;
}

std::shared_ptr<NPC> NPCFactory::loadFromStream(std::istream& is) {
    std::string type, name;
    double x, y;
    if (is >> type >> x >> y) {
        std::getline(is, name);
        // Убираем лишние пробелы в начале имени
        name.erase(0, name.find_first_not_of(" "));
        return createNPC(type, x, y, name);
    }
    return nullptr;
}