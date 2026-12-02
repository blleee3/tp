#pragma once
class Unit;
class Attacker {
public:
    virtual void attack(Unit* unit) = 0;
    virtual ~Attacker() {}
};
