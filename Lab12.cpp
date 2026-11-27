#include <iostream>
#include <string>
using namespace std;

class Antelope {
private:
    string name;
    string group;
    string place;
    int population;
public:
    void set(string n, string g, string p, int pop) {
        name = n;
        group = g;
        place = p;
        population = pop;
    }
    void get(string& n, string& g, string& p, int& pop) {
        n = name;
        g = group;
        p = place;
        pop = population;
    }

    // Перевантаження оператора присвоювання
    Antelope& operator=(const Antelope& a) {
        if (this != &a) {
            name = a.name;
            group = a.group;
            place = a.place;
            population = a.population;
        }
        return *this;
    }

    // Перевантаження оператора додавання
    Antelope operator+(const Antelope& a) {
        Antelope result;
        result.name = name + " + " + a.name;
        result.group = group + "+" + a.group;
        result.place = place + " + " + a.place;
        result.population = population + a.population;
        return result;
    }

    // Перевантаження оператора порівняння
    bool operator==(const Antelope& a) {
        return name == a.name &&
            group == a.group &&
            place == a.place &&
            population == a.population;
    }

    // Перевантаження оператора введення
    friend istream& operator>>(istream& in, Antelope& a) {
        cout << "Enter name: ";
        in >> a.name;
        cout << "Enter group: ";
        in >> a.group;
        cout << "Enter place: ";
        in >> a.place;
        cout << "Enter population: ";
        in >> a.population;
        return in;
    }

    // Перевантаження оператора виведення
    friend ostream& operator<<(ostream& out, const Antelope& a) {
        out << "Name: " << a.name << "\n";
        out << "Group: " << a.group << "\n";
        out << "Place: " << a.place << "\n";
        out << "Population: " << a.population << "\n";
        return out;
    }
};

int main() {
    Antelope a1, a2, a3;

    // Записуємо початкові дані
    a1.set("Dzheyran", "A", "Asia", 30000);
    a2.set("Gnu", "B", "Africa", 560000);
    a3.set("Beiza", "H", "Africa", 2500);

    cout << "Initial data:\n";
    cout << a1 << "\n";
    cout << a2 << "\n";
    cout << a3 << "\n";

    // Перевірка операторів
    Antelope a4;
    a4 = a1;

    cout << "After assignment:\n";
    cout << a4 << "\n";

    Antelope sum;
    sum = a1 + a2;

    cout << "After addition:\n";
    cout << sum << "\n";

    if (a1 == a4) {
        cout << "Antelopes are equal\n";
    }
    else {
        cout << "Antelopes are not equal\n";
    }

    Antelope a5;
    cout << "\nEnter new antelope:\n";
    cin >> a5;
    cout << "\nEntered antelope:\n";
    cout << a5;

    string name, group, place;
    int population;

    a1.get(name, group, place, population);

    cout << "\nData received using get():\n";
    cout << name << " " << group << " "
        << place << " " << population << "\n";

    return 0;
}