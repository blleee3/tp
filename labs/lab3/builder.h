#pragma once
#include <bits/stdc++.h>
using namespace std;

class Fort {
private:
    string name;
    vector<string> parts;

public:
    Fort(const string& name);
    void AddPart(const string& part);
    void SH();
};

class FortBuilder {
public:
    virtual ~FortBuilder() {}
    virtual void buildFoundation() = 0;
    virtual void buildWalls() = 0;
    virtual void buildTowers() = 0;
    virtual Fort* getResult() = 0;
};

class WoodFortBuilder : public FortBuilder {
private:
    Fort* fort;

public:
    WoodFortBuilder();
    void buildFoundation();
    void buildWalls();
    void buildTowers();
    Fort* getResult();
};

class StoneFortBuilder : public FortBuilder {
private:
    Fort* fort;

public:
    StoneFortBuilder();
    void buildFoundation();
    void buildWalls();
    void buildTowers();
    Fort* getResult();
};

class Director {
public:
    Fort* construct(FortBuilder& builder);
};
