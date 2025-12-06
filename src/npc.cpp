#include "../include/NPC.h"
#include "../include/visitor.h"
#include <cmath>


double NPC::distanceTo(const NPC& other) const {
    return p.dist(other.get_coord());
}

std::string Knight::getTypeStr() const {
        return "Knight";
}
void Knight::accept(Visitor& visitor) {
    visitor.visit(*this);
}

std::string Druid::getTypeStr() const {
        return "Druid";
}
void Druid::accept(Visitor& visitor) {
    visitor.visit(*this);
}

std::string Elf::getTypeStr() const {
        return "Elf";
}
void Elf::accept(Visitor& visitor) {
    visitor.visit(*this);
}
