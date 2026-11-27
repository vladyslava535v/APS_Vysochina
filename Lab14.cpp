#include <iostream>
using namespace std;

// Абстрактний клас
class AbstractArray {
public:
    virtual void setElement(int index, int value) = 0;
    virtual int getElement(int index) = 0;
    virtual void show() = 0;
    virtual int search(int value) = 0;
    virtual void clear() = 0;

    virtual ~AbstractArray() {}
};

// Клас-нащадок
class DynamicArray : public AbstractArray {
private:
    int* arr;
    int size;

public:
    DynamicArray() {
        size = 0;
        arr = nullptr;
    }

    DynamicArray(int n) {
        size = n;
        arr = new int[size];

        for (int i = 0; i < size; i++) {
            arr[i] = 0;
        }
    }

    DynamicArray(const DynamicArray& other) {
        size = other.size;
        arr = new int[size];

        for (int i = 0; i < size; i++) {
            arr[i] = other.arr[i];
        }
    }

    ~DynamicArray() {
        delete[] arr;
    }

    // Запис елемента масиву
    void setElement(int index, int value) {
        if (index >= 0 && index < size) {
            arr[index] = value;
        }
        else {
            cout << "Wrong index!\n";
        }
    }

    // Одержання елемента масиву
    int getElement(int index) {
        if (index >= 0 && index < size) {
            return arr[index];
        }

        cout << "Wrong index!\n";
        return -1;
    }

    void show() {
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << "\n";
    }

    // Пошук елемента
    int search(int value) {
        for (int i = 0; i < size; i++) {
            if (arr[i] == value) {
                return i;
            }
        }
        return -1;
    }

    void clear() {
        delete[] arr;
        arr = nullptr;
        size = 0;
    }
};

int main() {
    // Створення масиву
    DynamicArray a(5);

    // Заповнення
    a.setElement(0, 10);
    a.setElement(1, 20);
    a.setElement(2, 30);
    a.setElement(3, 40);
    a.setElement(4, 50);

    cout << "Initial array:\n";
    a.show();

    cout << "\nElement at index 2: ";
    cout << a.getElement(2) << "\n";

    cout << "\nSearch for 30:\n";
    int result = a.search(30);

    if (result != -1) {
        cout << "Element found at index: " << result << "\n";
    }
    else {
        cout << "Element not found!\n";
    }

    DynamicArray b(a);

    cout << "\nCopied array:\n";
    b.show();

    a.clear();

    cout << "\nArray after clearing:\n";
    a.show();

    return 0;
}