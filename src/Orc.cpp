#include "Orc.h"
#include "BattleVisitor.h"

Orc::Orc(const std::string& name, double x, double y)
    : NPC(name, x, y, NPCType::ORC) {}

void Orc::accept(BattleVisitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

bool Orc::canKill(const NPC& other) const {
    return other.getType() == NPCType::BEAR;
}
