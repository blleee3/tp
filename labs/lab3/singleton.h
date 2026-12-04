#pragma once
#include <bits/stdc++.h>
using namespace std;

class GameWorld {
private:
    static GameWorld* instance;
    vector <string> objects;

    GameWorld() {}
    GameWorld(const GameWorld&) = delete;
    GameWorld& operator=(const GameWorld&) = delete;

public:
    static GameWorld* getInstance();
    void AddObject(const string& name);
    void SHObjects();
};
