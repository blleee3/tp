#pragma once
#include <bits/stdc++.h>
using namespace std;

class Unit {
private:
    string name;
    int hp;

public:
    Unit(const string& name, int hp);
    string getName() { return name; }
    int getHp() { return hp; }
};

class ArmiaITR {
private:
    vector <Unit*> Armia;
    int position;

public:
    ArmiaITR(vector <Unit*> units);
    bool hasNext();
    Unit* NextUnit();
};

class Armia {
private:
    vector <Unit*> units;

public:
    ~Armia();
    void AddUnit(Unit* unit);
    int size();
    ArmiaITR* createITR();
};
