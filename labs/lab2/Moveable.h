#pragma once
class Moveable {
public:
    virtual void move(int x, int y) = 0;
    virtual ~Moveable() {}
};
