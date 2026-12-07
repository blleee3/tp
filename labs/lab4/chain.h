#pragma once
#include <bits/stdc++.h>
using namespace std;

enum ProblemType {
    Warn1,
    Warn2,
    Warn3
};

class Problem {
private:
    ProblemType type;
    string desc;

public:
    Problem(ProblemType type, const string& desc);
    ProblemType GetType() const { return type; }
    string getDesc() const { return desc; }
};

class Handler {
protected:
    Handler* nxt;

public:
    Handler() : nxt(nullptr) {}
    virtual ~Handler() {}
    void setNext(Handler* h) { nxt = h; }
    virtual void handle(const Problem& problem) = 0;
};

class Guard : public Handler {
public:
    void handle(const Problem& problem);
};

class Captain : public Handler {
public:
    void handle(const Problem& problem);
};

class Mayor : public Handler {
public:
    void handle(const Problem& problem);
};
