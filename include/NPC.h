#pragma once

#include <string>
#include <memory>
#include <iostream>

class BattleVisitor;

enum class NPCType {
    ORC,
    KNIGHT,
    BEAR
};

class NPC {
protected:
    std::string name_;
    double x_, y_;
    NPCType type_;
    bool alive_;

public:
    NPC(const std::string& name, double x, double y, NPCType type);
    virtual ~NPC() = default;

    const std::string& getName() const { return name_; }
    double getX() const { return x_; }
    double getY() const { return y_; }
    NPCType getType() const { return type_; }
    bool isAlive() const { return alive_; }

    void setPosition(double x, double y);
    void kill() { alive_ = false; }

    double distanceTo(const NPC& other) const;

    virtual void accept(BattleVisitor& visitor, NPC& other) = 0;
    virtual bool canKill(const NPC& other) const = 0;

    virtual void serialize(std::ostream& os) const;
    virtual void deserialize(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const NPC& npc);

    static std::string typeToString(NPCType type);
    static NPCType stringToType(const std::string& str);
};
