#pragma once
#include <bits/stdc++.h>
using namespace std;

class Mobik {
protected:
    string name;
public:
    Mobik(const string& name);
    virtual ~Mobik() {}
    virtual void SH() = 0;
};

class Building {
protected:
    string name;
public:
    Building(const string& name);
    virtual ~Building() {}
    virtual void SH() = 0;
};

class RaceFactory {
public:
    virtual ~RaceFactory() {}
    virtual Mobik* createMobik() = 0;
    virtual Building* createBuilding() = 0;
};

class HumanMobik : public Mobik {
public:
    HumanMobik();
    void SH();
};

class HumanHouse : public Building {
public:
    HumanHouse();
    void SH();
};

class HumansFactory : public RaceFactory {
public:
    Mobik* createMobik();
    Building* createBuilding();
};

class OrcMobik : public Mobik {
public:
    OrcMobik();
    void SH();
};

class OrcTower : public Building {
public:
    OrcTower();
    void SH();
};

class OrcsFactory : public RaceFactory {
public:
    Mobik* createMobik();
    Building* createBuilding();
};
