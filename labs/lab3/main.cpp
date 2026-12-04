#include <bits/stdc++.h>
#include "singleton.h"
#include "factory_method.h"
#include "abstract_factory.h"
#include "builder.h"

using namespace std;

GameWorld* GameWorld::instance = nullptr;

GameWorld* GameWorld::getInstance() {
    if (instance == nullptr) {
        instance = new GameWorld();
        cout << "GameWorld created!" << endl;
    }
    return instance;
}

void GameWorld::AddObject(const string& name) {
    objects.push_back(name);
}

void GameWorld::SHObjects() {
    cout << "Objects in world:" << endl;
    for (int i = 0; i<(int)objects.size(); i++) cout << "  - " << objects[i] << endl;
}

Unit::Unit(const string& name, int hp) : name(name), hp(hp) {}

Knight::Knight() : Unit("Knight", 100) {}
void Knight::SH() {
    cout << "Knight (hp: " << hp << ")" << endl;
}

Mage::Mage() : Unit("Mage", 70) {}
void Mage::SH() {
    cout << "Mage (hp: " << hp << ")" << endl;
}

Unit* KnightFactory::createUnit() {
    cout << "KnightFactory creates a Knight" << endl;
    return new Knight();
}

Unit* MageFactory::createUnit() {
    cout << "MageFactory creates a Mage" << endl;
    return new Mage();
}

Mobik::Mobik(const string& name) : name(name) {}
Building::Building(const string& name) : name(name) {}

HumanMobik::HumanMobik() : Mobik("Swordman") {}
void HumanMobik::SH() {
    cout << "Human Warrior: Swordman" << endl;
}

HumanHouse::HumanHouse() : Building("House") {}
void HumanHouse::SH() {
    cout << "Human building: House" << endl;
}

OrcMobik::OrcMobik() : Mobik("Grunt") {}
void OrcMobik::SH() {
    cout << "Orc Warrior: Grunt" << endl;
}

OrcTower::OrcTower() : Building("Watchtower") {}
void OrcTower::SH() {
    cout << "Orc building: Watchtower" << endl;
}

Mobik* HumansFactory::createMobik() { return new HumanMobik(); }
Building* HumansFactory::createBuilding() { return new HumanHouse(); }
Mobik* OrcsFactory::createMobik() { return new OrcMobik(); }
Building* OrcsFactory::createBuilding() { return new OrcTower(); }

Fort::Fort(const string& name) : name(name) {}

void Fort::AddPart(const string& part) {
    parts.push_back(part);
}

void Fort::SH() {
    cout << "Fort \"" << name << "\" parts:" << endl;
    for (int i = 0; i < (int)parts.size(); i++) cout << "  - " << parts[i] << endl;
}

WoodFortBuilder::WoodFortBuilder() {
    fort = new Fort("Wooden fort");
}

void WoodFortBuilder::buildFoundation() { fort->AddPart("wooden foundation"); }
void WoodFortBuilder::buildWalls()      { fort->AddPart("wooden walls"); }
void WoodFortBuilder::buildTowers()     { fort->AddPart("wooden towers"); }
Fort* WoodFortBuilder::getResult()      { return fort; }

StoneFortBuilder::StoneFortBuilder() {
    fort = new Fort("Stone fort");
}

void StoneFortBuilder::buildFoundation() { fort->AddPart("stone foundation"); }
void StoneFortBuilder::buildWalls()      { fort->AddPart("stone walls"); }
void StoneFortBuilder::buildTowers()     { fort->AddPart("stone towers"); }
Fort* StoneFortBuilder::getResult()      { return fort; }

Fort* Director::construct(FortBuilder& builder) {
    builder.buildFoundation();
    builder.buildWalls();
    builder.buildTowers();
    return builder.getResult();
}
int main() {
    cout << "    Singleton" << endl;
    GameWorld* world = GameWorld::getInstance();
    world->AddObject("Hero");
    world->AddObject("Village");
    world->SHObjects();
    GameWorld* sameWorld = GameWorld::getInstance();
    cout << "Same instance: " << (world == sameWorld ? "yes" : "no") << endl;

    cout << endl << "    Factory Method" << endl;
    UnitFactory* factory1 = new KnightFactory();
    Unit* knight = factory1->createUnit();
    knight->SH();

    UnitFactory* factory2 = new MageFactory();
    Unit* mage = factory2->createUnit();
    mage->SH();

    cout << endl << "    Abstract Factory" << endl;
    RaceFactory* humans = new HumansFactory();
    Mobik* hw = humans->createMobik();
    Building* hb = humans->createBuilding();
    hw->SH();
    hb->SH();

    RaceFactory* orcs = new OrcsFactory();
    Mobik* ow = orcs->createMobik();
    Building* ob = orcs->createBuilding();
    ow->SH();
    ob->SH();

    cout << endl << "    Builder" << endl;
    Director director;
    WoodFortBuilder woodBuilder;
    Fort* woodFort = director.construct(woodBuilder);
    woodFort->SH();

    StoneFortBuilder stoneBuilder;
    Fort* stoneFort = director.construct(stoneBuilder);
    stoneFort->SH();

    delete knight;
    delete mage;
    delete factory1;
    delete factory2;
    delete hw;
    delete hb;
    delete ow;
    delete ob;
    delete humans;
    delete orcs;
    delete woodFort;
    delete stoneFort;
    delete GameWorld::getInstance();

    return 0;
}
