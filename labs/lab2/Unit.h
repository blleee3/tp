#pragma once
#include "GameObject.h"

class Unit : public GameObject {
protected:
    float hp,maxHp;

public:
    Unit(int id, string name, int x, int y, float maxHp);
    bool isAlive();
    float getHp();
    void receiveDamage(float damage);
};
