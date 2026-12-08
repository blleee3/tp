#pragma once
#include <bits/stdc++.h>
using namespace std;

class SH {
public:
    virtual ~SH() {}
    virtual void open() = 0;
};

class RealSH : public SH {public: void open();};

class SHProb : public SH {
private:
    RealSH* v;
    bool isK;

public:
    SHProb(bool isK);
    ~SHProb();
    void open();
};
