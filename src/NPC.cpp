#include "NPC.h"
#include <cmath>

NPC::NPC(const std::string& name, double x, double y, NPCType type)
    : name_(name), x_(x), y_(y), type_(type), alive_(true) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        throw std::invalid_argument("Coordinates must be in range [0, 500]");
    }
}

void NPC::setPosition(double x, double y) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        throw std::invalid_argument("Coordinates must be in range [0, 500]");
    }
    x_ = x;
    y_ = y;
}

double NPC::distanceTo(const NPC& other) const {
    double dx = x_ - other.x_;
    double dy = y_ - other.y_;
    return std::sqrt(dx * dx + dy * dy);
}

void NPC::serialize(std::ostream& os) const {
    os << typeToString(type_) << " " << name_ << " " << x_ << " " << y_ << " " << alive_;
}

void NPC::deserialize(std::istream& is) {
    std::string type_str;
    is >> type_str >> name_ >> x_ >> y_ >> alive_;
    type_ = stringToType(type_str);
}

std::ostream& operator<<(std::ostream& os, const NPC& npc) {
    os << NPC::typeToString(npc.type_) << " \"" << npc.name_ 
       << "\" at (" << npc.x_ << ", " << npc.y_ << ")";
    if (!npc.alive_) {
        os << " [DEAD]";
    }
    return os;
}

std::string NPC::typeToString(NPCType type) {
    switch (type) {
        case NPCType::ORC: return "Orc";
        case NPCType::KNIGHT: return "Knight";
        case NPCType::BEAR: return "Bear";
        default: return "Unknown";
    }
}

NPCType NPC::stringToType(const std::string& str) {
    if (str == "Orc") return NPCType::ORC;
    if (str == "Knight") return NPCType::KNIGHT;
    if (str == "Bear") return NPCType::BEAR;
    throw std::invalid_argument("Unknown NPC type: " + str);
}
