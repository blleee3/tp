#pragma once

#include <bits/stdc++.h>

using namespace std;

struct Category {
    int id;
    string name;
};

struct Product {
    int id;
    string name;
    double price;
    int categoryId;
};
