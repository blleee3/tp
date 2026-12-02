#pragma once
using namespace std;

class GameObject {
protected:
    int id;
    string name;
    int x,y;

public:
    GameObject(int id, string name, int x, int y);
    virtual ~GameObject() {}

    int getId();
    string getName();
    int getX(),getY();
    void setX(int x);
    void setY(int y);
};
