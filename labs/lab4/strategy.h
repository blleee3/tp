#pragma once
#include <bits/stdc++.h>
using namespace std;

class AttackStrat {
public:
    virtual ~AttackStrat() {}
    virtual void attack(const string& HeroName) = 0;
};

class MAttack : public AttackStrat {
public:
    void attack(const string& HeroName);
};

class LAttack : public AttackStrat {
public:
    void attack(const string& HeroName);
};

class MagAttack : public AttackStrat {
public:
    void attack(const string& HeroName);
};

class Hero {
private:
    string name;
    AttackStrat* strategy;

public:
    Hero(const string& name);
    ~Hero();
    void setStrat(AttackStrat* s);
    void attack();
};
