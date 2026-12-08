#include <bits/stdc++.h>
#include "proxy.h"
#include "adapter.h"
#include "bridge.h"

using namespace std;

void RealSH::open() {
    cout << "RealVault opened! Inside: 100 gold coins" << endl;
}

SHProb::SHProb(bool isK) : v(new RealSH()), isK(isK) {}

SHProb::~SHProb() {
    delete v;
}

void SHProb::open() {
    if (isK) {
        cout << "VaultProxy: the key fits, opening the real vault..." << endl;
        v->open();
    } else {
        cout << "VaultProxy: access denied, the key is required!" << endl;
    }
}

void OwlPost::WW(const string& text) {
    cout << "OwlPost delivers a letter: " << text << endl;
}

void Curraa::send(const string& msg) {
    cout << "HorseCourier delivers the message: " << msg << endl;
}

OwlAdap::OwlAdap(OwlPost* owl) : owl(owl) {}

void OwlAdap::send(const string& msg) {
    owl->WW(msg);
}

void FireEf::apply(const string& t) {
    cout << "Fire enchantment sets " << t << " on fire: +20 damage" << endl;
}

void IceEf::apply(const string& t) {
    cout << "Ice enchantment freezes " << t << ": +15 damage" << endl;
}

wp::wp(ef* kolik) : kolik(kolik) {}

SM::SM(ef* kolik) : wp(kolik) {}
void SM::attack(const string& t) {
    cout << "Sword strikes " << t << "!" << endl;
    kolik->apply(t);
}

Bow::Bow(ef* kolik) : wp(kolik) {}
void Bow::attack(const string& t) {
    cout << "Bow shoots " << t << "!" << endl;
    kolik->apply(t);
}

int main() {
    cout << "    Proxy" << endl;
    SH* owos = new SHProb(false);
    SH* owner = new SHProb(true);
    owos->open();
    owner->open();
    delete owos;
    delete owner;

    cout << endl << "    Adapter" << endl;
    OwlPost* post = new OwlPost();
    flag* cura = new Curraa();
    flag* owl = new OwlAdap(post);
    cura->send("The dragon is dead!");
    owl->send("The dragon is dead!");
    delete post;
    delete cura;
    delete owl;

    cout << endl << "    Bridge" << endl;
    ef* fire = new FireEf();
    ef* ice = new IceEf();
    wp* FireS = new SM(fire);
    wp* IceB = new Bow(ice);
    wp* FireB = new Bow(fire);
    FireS->attack("the orc");
    IceB->attack("the troll");
    FireB->attack("the troll");

    delete FireS;
    delete IceB;
    delete FireB;
    delete fire;
    delete ice;

    return 0;
}
