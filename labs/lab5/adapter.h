#pragma once
#include <bits/stdc++.h>
using namespace std;

class OwlPost {
public:
    void WW(const string& text);
};

class flag {
public:
    virtual ~flag() {}
    virtual void send(const string& msg) = 0;
};

class Curraa : public flag {
public:
    void send(const string& msg);
};

class OwlAdap : public flag {
private:
    OwlPost* owl;

public:
    OwlAdap(OwlPost* owl);
    void send(const string& msg);
};
