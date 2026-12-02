#pragma once
#include "Unit.h"
#include "Attacker.h"
#include "Moveable.h"

class Archer : public Unit, public Attacker, public Moveable {
private:
    int damage;

public:
    Archer(int id, string name, int x, int y, float maxHp, int damage);

    void attack(Unit* unit) override;
    void move(int x, int y) override;
};
