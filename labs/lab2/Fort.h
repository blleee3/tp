#pragma once
#include "Building.h"
#include "Attacker.h"

class Fort : public Building, public Attacker {
private:
    int damage;

public:
    Fort(int id, string name, int x, int y, int damage);

    void attack(Unit* unit) override;
};
