#pragma once

#include <bits/stdc++.h>
#include <sqlite_orm/sqlite_orm.h>

#include "Models.h"

using namespace std;
using namespace sqlite_orm;

inline auto StorINF(const string& path) {
    return make_storage(path,
        make_table("categories",
            make_column("id", &Category::id, primary_key().autoincrement()),
            make_column("name", &Category::name)),
        make_table("products",
            make_column("id", &Product::id, primary_key().autoincrement()),
            make_column("name", &Product::name),
            make_column("price", &Product::price),
            make_column("category_id", &Product::categoryId),
            foreign_key(&Product::categoryId).references(&Category::id).on_delete.cascade()));
}

using Storage = decltype(StorINF(""));
