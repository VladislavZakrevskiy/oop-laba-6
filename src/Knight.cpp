#include "Knight.h"
#include "BattleVisitor.h"

Knight::Knight(const std::string& name, double x, double y)
    : NPC(name, x, y, NPCType::KNIGHT) {}

void Knight::accept(BattleVisitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

bool Knight::canKill(const NPC& other) const {
    return other.getType() == NPCType::ORC;
}
