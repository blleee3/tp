#include <bits/stdc++.h>

#include "Database.h"
#include "Models.h"

using namespace std;
using namespace sqlite_orm;

int createCategory(Storage& storage, const string& name) {
    Category category{0, name};
    return storage.insert(category);
}

int createProduct(Storage& storage, const string& name, double price, int categoryId) {
    Product product{0, name, price, categoryId};
    return storage.insert(product);
}

vector <Product> getProductsByCategory(Storage& storage, int categoryId) {
    return storage.get_all <Product>(where(c(&Product::categoryId) == categoryId));
}

void updateProductCategory(Storage& storage, int productId, int newCategoryId) {
    Product product = storage.get <Product>(productId);
    product.categoryId = newCategoryId;
    storage.update(product);
}

void deleteCategory(Storage& storage, int categoryId) {
    storage.remove <Category>(categoryId);
}

void printAll(Storage& storage) {
    for (auto& category : storage.get_all<Category>()) {
        cout << category.name << " (id = " << category.id << "):" << endl;
        auto products = getProductsByCategory(storage, category.id);
        if (products.empty()) cout << "    no products" << endl;
        for (auto& product : products) cout << "    " << product.id << ". " << product.name << " - " << product.price << endl;
    }
    cout << "Total products: " << storage.count<Product>() << endl << endl;
}

int main() {
    remove("shop.db");
    auto storage = StorINF("shop.db");
    storage.sync_schema();

    cout << fixed << setprecision(2);

    int ph = createCategory(storage, "Phones");
    int lap = createCategory(storage, "Laptops");

    createProduct(storage, "Samsung Galaxy A55", 420.00, ph);
    createProduct(storage, "Xiaomi Redmi Note 13", 250.00, ph);
    int macbook = createProduct(storage, "MacBook Air M2", 1100.00, ph);
    createProduct(storage, "Lenovo IdeaPad 3", 650.00, lap);

    cout << "--- Create ---" << endl;
    printAll(storage);

    updateProductCategory(storage, macbook, lap);
    cout << "--- Update: MacBook moved to Laptops ---" << endl;
    printAll(storage);

    deleteCategory(storage, ph);
    cout << "--- Delete: category Phones ---" << endl;
    printAll(storage);

    return 0;
}
