#include <bits/stdc++.h>
#include "strategy.h"
#include "chain.h"
#include "iterator.h"

using namespace std;

void MAttack::attack(const string& HeroName) {
    cout << HeroName << " swings the sword!" << endl;
}

void LAttack::attack(const string& HeroName) {
    cout << HeroName << " shoots an arrow!" << endl;
}

void MagAttack::attack(const string& HeroName) {
    cout << HeroName << " casts a fireball!" << endl;
}

Hero::Hero(const string& name) : name(name), strategy(nullptr) {}

Hero::~Hero() {
    delete strategy;
}

void Hero::setStrat(AttackStrat* s) {
    delete strategy;
    strategy = s;
}

void Hero::attack() {
    if (strategy != nullptr) strategy->attack(name);
        else cout << name << " has no weapon!" << endl;
}

Problem::Problem(ProblemType type, const string& desc): type(type), desc(desc) {}

void Guard::handle(const Problem& problem) {
    if (problem.GetType() == Warn1) {
        cout << "Guard handles the problem: " << problem.getDesc() << endl;
    } else if (nxt != nullptr) {
        cout << "Guard passes the problem up..." << endl;
        nxt->handle(problem);
    }
}

void Captain::handle(const Problem& problem) {
    if (problem.GetType() == Warn2) cout << "Captain handles the problem: " << problem.getDesc() << endl;
        else if (nxt != nullptr) {
            cout << "Captain passes the problem up..." << endl;
            nxt->handle(problem);
        }
}

void Mayor::handle(const Problem& problem) {
    if (problem.GetType() == Warn3) cout << "Mayor handles the problem: " << problem.getDesc() << endl;
        else cout << "Mayor: nobody can handle this problem!" << endl;
}

Unit::Unit(const string& name, int hp) : name(name), hp(hp) {}

ArmiaITR::ArmiaITR(vector <Unit*> units) : Armia(units), position(0) {}

bool ArmiaITR::hasNext() {
    return position < (int)Armia.size();
}

Unit* ArmiaITR::NextUnit() {
    if (hasNext()) return Armia[position++];
    return nullptr;
}

Armia::~Armia() {
    for (int i = 0; i < (int)units.size(); i++) delete units[i];
}

void Armia::AddUnit(Unit* unit) {
    units.push_back(unit);
}

int Armia::size() {
    return (int)units.size();
}

ArmiaITR* Armia::createITR() {
    return new ArmiaITR(units);
}

int main() {
    cout << "    Strategy" << endl;
    Hero* hero = new Hero("Aragorn");
    hero->attack();

    cout << "Hero takes a sword..." << endl;
    hero->setStrat(new MAttack());
    hero->attack();

    cout << "Hero takes a bow..." << endl;
    hero->setStrat(new LAttack());
    hero->attack();

    cout << "Hero learns magic..." << endl;
    hero->setStrat(new MagAttack());
    hero->attack();

    cout << endl << "    Chain of Responsibility" << endl;
    Guard* guard = new Guard();
    Captain* captain = new Captain();
    Mayor* mayor = new Mayor();
    guard->setNext(captain);
    captain->setNext(mayor);

    Problem p1(Warn1, "a fence is broken");
    Problem p2(Warn2, "a wolf pack attacked the village");
    Problem p3(Warn3, "the enemy army is approaching");

    guard->handle(p1);
    cout << endl;
    guard->handle(p2);
    cout << endl;
    guard->handle(p3);

    cout << endl << "    Iterator" << endl;
    Armia* armia = new Armia();
    armia->AddUnit(new Unit("Knight", 100));
    armia->AddUnit(new Unit("Archer", 80));
    armia->AddUnit(new Unit("Mage", 70));

    cout << "Army size: " << armia->size() << endl;
    ArmiaITR* it = armia->createITR();
    while (it->hasNext()) {
        Unit* u = it->NextUnit();
        cout << "  - " << u->getName() << " (hp: " << u->getHp() << ")" << endl;
    }
    delete it;

    delete hero;
    delete guard;
    delete captain;
    delete mayor;
    delete armia;

    return 0;
}
