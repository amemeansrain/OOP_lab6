#include "../include/observer.h"
#include <iostream>

// Реализация ConsoleObserver
void ConsoleObserver::onFight(const std::string& attacker, const std::string& defender, bool defenderDied) {
    std::cout << attacker << " атакует " << defender;
    if (defenderDied) {
        std::cout << " и убивает!";
    } else {
        std::cout << ", но " << defender << " выживает!";
    }
    std::cout << std::endl;
}

// Реализация FileObserver
FileObserver::FileObserver() : file("log.txt", std::ios::app) {}

void FileObserver::onFight(const std::string& attacker, const std::string& defender, bool defenderDied) {
    file << attacker << " атакует " << defender;
    if (defenderDied) {
        file << " и убивает!";
    } else {
        file << ", но " << defender << " выживает!";
    }
    file << std::endl;
}