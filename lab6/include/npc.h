#ifndef NPC_H
#define NPC_H

#include <string>
#include <iostream>
#include <memory>

class Visitor;

// Абстрактный класс NPC
class NPC {
protected:
    double x, y;
    std::string name;

public:
    NPC(double x, double y, const std::string& name);
    virtual ~NPC() = default;

    double getX() const { return x; }
    double getY() const { return y; }
    const std::string& getName() const { return name; }
    virtual std::string getType() const = 0;

    double distanceTo(const NPC& other) const;
    virtual void save(std::ostream& os) const;
    virtual void accept(Visitor& visitor) = 0;
};

// Конкретные классы NPC
class Dragon : public NPC {
public:
    Dragon(double x, double y, const std::string& name);
    std::string getType() const override;
    void accept(Visitor& visitor) override;
};

class Bull : public NPC {
public:
    Bull(double x, double y, const std::string& name);
    std::string getType() const override;
    void accept(Visitor& visitor) override;
};

class Toad : public NPC {
public:
    Toad(double x, double y, const std::string& name);
    std::string getType() const override;
    void accept(Visitor& visitor) override;
};

#endif