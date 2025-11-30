#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <fstream>
#include <memory>

// Observer интерфейс
class Observer {
public:
    virtual ~Observer() = default;
    virtual void onFight(const std::string& attacker, const std::string& defender, bool defenderDied) = 0;
};

// Конкретные Observer'ы
class ConsoleObserver : public Observer {
public:
    void onFight(const std::string& attacker, const std::string& defender, bool defenderDied) override;
};

class FileObserver : public Observer {
    std::ofstream file;
public:
    FileObserver();
    void onFight(const std::string& attacker, const std::string& defender, bool defenderDied) override;
};

#endif