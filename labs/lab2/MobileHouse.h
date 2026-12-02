#pragma once
#include "Building.h"
#include "Moveable.h"

class MobileHouse : public Building, public Moveable {
public:
    MobileHouse(int id, string name, int x, int y);

    void move(int x, int y) override;
};
