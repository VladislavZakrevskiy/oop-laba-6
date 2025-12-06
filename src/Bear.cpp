#include "Bear.h"
#include "BattleVisitor.h"

Bear::Bear(const std::string& name, double x, double y)
    : NPC(name, x, y, NPCType::BEAR) {}

void Bear::accept(BattleVisitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

bool Bear::canKill(const NPC& other) const {
    return other.getType() == NPCType::KNIGHT;
}
