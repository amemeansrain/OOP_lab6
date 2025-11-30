#include <iostream>
#include "include/dungeon.h"
#include "include/factory.h"
#include "include/observer.h"

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        ::testing::InitGoogleTest(&argc, argv);
        return RUN_ALL_TESTS();
    }
    
    // Пример использования
    Dungeon dungeon;
    
    // Добавляем Observer'ы
    auto consoleObserver = std::make_shared<ConsoleObserver>();
    auto fileObserver = std::make_shared<FileObserver>();
    dungeon.addObserver(consoleObserver);
    dungeon.addObserver(fileObserver);
    
    // Создаем NPC
    dungeon.addNPC(NPCFactory::createNPC("Dragon", 50, 50, "Smaug"));
    dungeon.addNPC(NPCFactory::createNPC("Bull", 60, 60, "Ferdinand"));
    dungeon.addNPC(NPCFactory::createNPC("Toad", 70, 70, "Kermit"));
    dungeon.addNPC(NPCFactory::createNPC("Dragon", 200, 200, "Toothless"));
    dungeon.addNPC(NPCFactory::createNPC("Bull", 210, 210, "AngryBull"));
    dungeon.addNPC(NPCFactory::createNPC("Toad", 220, 220, "Froggy"));
    
    std::cout << "До боя:\n";
    dungeon.printNPCs();
    
    // Запускаем бой
    std::cout << "\n=== НАЧАЛО БОЯ ===\n";
    dungeon.combat(15);
    std::cout << "=== КОНЕЦ БОЯ ===\n";
    
    std::cout << "\nПосле боя:\n";
    dungeon.printNPCs();
    
    // Сохраняем в файл
    dungeon.saveToFile("dungeon.txt");
    std::cout << "\nСостояние подземелья сохранено в файл 'dungeon.txt'\n";
    std::cout << "Лог боя сохранен в файл 'log.txt'\n";
    
    return 0;
}