#include <bits/stdc++.h>
#include "GameObject.h"
#include "Unit.h"
#include "Archer.h"
#include "Building.h"
#include "Fort.h"
#include "MobileHouse.h"

using namespace std;

GameObject::GameObject(int id, string name, int x, int y)
    : id(id), name(name), x(x), y(y) {}
int GameObject::getId() { return id; }
string GameObject::getName() { return name; }
int GameObject::getX() { return x; }
int GameObject::getY() { return y; }
void GameObject::setX(int x) { this->x = x; }
void GameObject::setY(int y) { this->y = y; }

Unit::Unit(int id, string name, int x, int y, float maxHp)
    : GameObject(id, name, x, y), hp(maxHp), maxHp(maxHp) {}
bool Unit::isAlive() { return hp > 0; }
float Unit::getHp() { return hp; }
void Unit::receiveDamage(float damage) {
    hp -= damage;
    if (hp < 0) hp = 0;
    cout << getName() << " took " << damage << " damage. HP left: " << hp << endl;
}

Archer::Archer(int id, string name, int x, int y, float maxHp, int damage)
    : Unit(id, name, x, y, maxHp), damage(damage) {}
void Archer::attack(Unit* unit) {
    cout << getName() << " shoots bow at " << unit->getName() << "!" << endl;
    unit->receiveDamage(damage);
}
void Archer::move(int x, int y) {
    cout << getName() << " moves to (" << x << ", " << y << ")" << endl;
    setX(x);
    setY(y);
}

Building::Building(int id, string name, int x, int y)
    : GameObject(id, name, x, y), built(false) {}
bool Building::isBuilt() { return built; }
void Building::build() {
    built = true;
    cout << getName() << " successfully built!" << endl;
}

Fort::Fort(int id, string name, int x, int y, int damage)
    : Building(id, name, x, y), damage(damage) {}
void Fort::attack(Unit* unit) {
    if (isBuilt()) {
        cout << getName() << " shoots cannons at " << unit->getName() << "!" << endl;
        unit->receiveDamage(damage);
    } else {
        cout << getName() << " is not built yet, cannot shoot!" << endl;
    }
}

MobileHouse::MobileHouse(int id, string name, int x, int y)
    : Building(id, name, x, y) {}
void MobileHouse::move(int x, int y) {
    if (isBuilt()) {
        cout << getName() << " moves to (" << x << ", " << y << ")" << endl;
        setX(x);
        setY(y);
    } else {
        cout << getName() << " is not built yet!" << endl;
    }
}

int main() {
    Archer* archer = new Archer(1, "Legolas", 10, 10, 100.0f, 25);
    Unit* enemy = new Unit(2, "Orc", 20, 20, 80.0f);

    archer->attack(enemy);
    archer->move(15, 15);

    Fort* fort = new Fort(3, "Fortress", 0, 0, 50);
    fort->attack(enemy);
    fort->build();
    fort->attack(enemy);

    MobileHouse* house = new MobileHouse(4, "House", 5, 5);
    house->move(6, 6);
    house->build();
    house->move(6, 6);

    delete archer;
    delete enemy;
    delete fort;
    delete house;

    return 0;
}
