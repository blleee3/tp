#pragma once
#include <bits/stdc++.h>
using namespace std;

class ef {
public:
    virtual ~ef() {}
    virtual void apply(const string& t) = 0;
};

class FireEf : public ef {
public:
    void apply(const string& t);
};

class IceEf : public ef {
public:
    void apply(const string& t);
};

class wp {
protected:
    ef* kolik;

public:
    wp(ef* kolik);
    virtual ~wp() {}
    virtual void attack(const string& t) = 0;
};

class SM : public wp {
public:
    SM(ef* kolik);
    void attack(const string& t);
};

class Bow : public wp {
public:
    Bow(ef* kolik);
    void attack(const string& t);
};
