#pragma once
#include "GameObject.h"

class Building : public GameObject {
protected:
    bool built;

public:
    Building(int id, string name, int x, int y);

    bool isBuilt();
    void build();
};
