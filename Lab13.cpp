#include <iostream>
#include <string>
using namespace std;

// Клас Товар
class Product {
public:
    string name;
    float price;
    int quantity;
    Product* next;

    // Конструктор за замовчуванням, з параметтрами та копіювання
    Product() {
        name = "";
        price = 0;
        quantity = 0;
        next = nullptr;
    }

    Product(string n, float p, int q) {
        name = n;
        price = p;
        quantity = q;
        next = nullptr;
    }

    Product(const Product& p) {
        name = p.name;
        price = p.price;
        quantity = p.quantity;
        next = nullptr;
    }

    // Деструктор
    ~Product()
    {
    }

    // Виведення інформації про товар
    void show() {
        cout << "Name: " << name << "\n";
        cout << "Price: " << price << "\n";
        cout << "Quantity: " << quantity << "\n";
    }
};

class Shop {
private:
    Product* head;

public:
    Shop() {
        head = nullptr;
    }

    Shop(string n, float p, int q) {
        head = new Product(n, p, q);
    }

    Shop(const Shop& s) {
        head = nullptr;

        Product* current = s.head;

        while (current != nullptr) {
            insert(current->name, current->price,
                current->quantity, getLength() + 1);
            current = current->next;
        }
    }

    ~Shop()
    {
        clear();
    }

    // Підрахунок товарів
    int getLength() {
        int count = 0;
        Product* current = head;

        while (current != nullptr) {
            count++;
            current = current->next;
        }

        return count;
    }

    // Вставлення товару у задане місце
    void insert(string n, float p, int q, int position) {
        if (position < 1 || position > getLength() + 1) {
            cout << "Wrong position!\n";
            return;
        }

        Product* newProduct = new Product(n, p, q);

        if (position == 1) {
            newProduct->next = head;
            head = newProduct;
        }
        else {
            Product* current = head;

            for (int i = 1; i < position - 1; i++) {
                current = current->next;
            }

            newProduct->next = current->next;
            current->next = newProduct;
        }
    }

    // Виведення списку товарів
    void showAll() {
        if (head == nullptr) {
            cout << "Shop is empty!\n";
            return;
        }

        Product* current = head;
        int number = 1;
        while (current != nullptr) {
            cout << "\nProduct " << number << ":\n";
            current->show();

            current = current->next;
            number++;
        }
    }

    // Пошук товару
    void search(string n) {
        Product* current = head;
        bool found = false;

        while (current != nullptr) {
            if (current->name == n) {
                cout << "\nProduct found:\n";
                current->show();
                found = true;
            }

            current = current->next;
        }

        if (!found) {
            cout << "Product not found!\n";
        }
    }

    // Очищення списку
    void clear() {
        Product* current = head;

        while (current != nullptr) {
            Product* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
    }
};

int main() {
    // Створення магазину, додавання товару і виведення списку
    Shop shop;

    shop.insert("Milk", 40, 10, 1);
    shop.insert("Bread", 25, 20, 2);
    shop.insert("Apple", 30, 15, 3);

    cout << "Initial list:\n";
    shop.showAll();

    // Вставлення товару на друге місце
    shop.insert("Cheese", 120, 5, 2);

    cout << "\nList after insertion:\n";
    shop.showAll();

    cout << "\nSearch:\n";
    shop.search("Bread");

    // Створення копії магазину
    Shop shop2(shop);

    cout << "\nCopied shop:\n";
    shop2.showAll();

    // Очищення списку
    shop.clear();
    cout << "\nShop after clearing:\n";
    shop.showAll();

    return 0;
}