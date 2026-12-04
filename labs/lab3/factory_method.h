#pragma once
#include <bits/stdc++.h>
using namespace std;

class Unit {
protected:
    string name;
    int hp;

public:
    Unit(const string& name, int hp);
    virtual ~Unit() {}
    virtual void SH() = 0;
    string getName() { return name; }
};

class UnitFactory {
public:
    virtual ~UnitFactory() {}
    virtual Unit* createUnit() = 0;
};

class Knight : public Unit {
public:
    Knight();
    void SH();
};

class Mage : public Unit {
public:
    Mage();
    void SH();
};

class KnightFactory : public UnitFactory {
public:
    Unit* createUnit();
};

class MageFactory : public UnitFactory {
public:
    Unit* createUnit();
};
