#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
using namespace std;

// T must be default-constructible and copy-assignable
template <typename T>
class MyVector {
private:
    T* data;
    int count;
    int cap;

    // Allocate a larger array, copy the elements, free the old one
    void resize(int newCap) {
        T* newData = new T[newCap];
        try {
            for (int i = 0; i < count; ++i)
                newData[i] = data[i];
        } catch (...) {
            delete[] newData;
            throw;
        }
        delete[] data;
        data = newData;
        cap = newCap;
    }

    void checkIndex(int index) const {
        if (index < 0 || index >= count)
            throw out_of_range("Index out of range");
    }

public:
    MyVector() : data(new T[2]), count(0), cap(2) {}

    // Deep copy
    MyVector(const MyVector& other)
        : data(new T[other.cap]), count(other.count), cap(other.cap) {
        try {
            for (int i = 0; i < count; ++i)
                data[i] = other.data[i];
        } catch (...) {
            delete[] data;
            throw;
        }
    }

    // Copy-and-swap
    MyVector& operator=(MyVector other) {
        swap(data, other.data);
        swap(count, other.count);
        swap(cap, other.cap);
        return *this;
    }

    ~MyVector() {
        delete[] data;
    }

    void push_back(const T& value) {
        if (count == cap) {
            T copy = value;
            resize(cap * 2);
            data[count] = copy;
        } else {
            data[count] = value;
        }
        ++count;
    }

    void pop_back() {
        if (count == 0)
            throw out_of_range("pop_back on empty vector");
        --count;
    }

    // Removes all elements, keeps the capacity
    void clear() {
        count = 0;
    }

    T& operator[](int index) {
        checkIndex(index);
        return data[index];
    }

    const T& operator[](int index) const {
        checkIndex(index);
        return data[index];
    }

    int size() const { return count; }
    int capacity() const { return cap; }
};

class Customer {
private:
    int id;
    string name;
    double balance;

public:
    Customer() : id(0), name(""), balance(0.0) {}
    Customer(int id, const string& name, double balance)
        : id(id), name(name), balance(balance) {}

    void setBalance(double value) { balance = value; }

    friend ostream& operator<<(ostream& out, const Customer& c) {
        return out << "{" << c.id << ", " << c.name << ", " << c.balance << "}";
    }
};

template <typename T>
void print(const string& label, const MyVector<T>& v) {
    cout << label << " [size=" << v.size() << ", cap=" << v.capacity() << "]: ";
    for (int i = 0; i < v.size(); ++i)
        cout << v[i] << ' ';
    cout << '\n';
}

int main() {
    cout << "--- int ---\n";
    MyVector<int> numbers;
    for (int i = 1; i <= 9; ++i) {
        numbers.push_back(i * 10);
        cout << "size=" << numbers.size() << " cap=" << numbers.capacity() << '\n';
    }
    numbers[0] = 99;
    numbers.pop_back();
    print("numbers", numbers);

    MyVector<int> copy = numbers;
    copy[0] = 1;
    print("original", numbers);
    print("copy", copy);

    numbers.clear();
    print("cleared", numbers);
    numbers.push_back(5);
    print("reused", numbers);

    numbers = copy;
    numbers = numbers;            // self-assignment
    print("assigned", numbers);

    cout << "--- double ---\n";
    MyVector<double> prices;
    prices.push_back(1.5);
    prices.push_back(2.75);
    prices.push_back(prices[0]);  // own element, during resize
    print("prices", prices);

    cout << "--- Customer ---\n";
    MyVector<Customer> customers;
    customers.push_back(Customer(1, "Ali", 500));
    customers.push_back(Customer(2, "Mona", 1200.5));
    customers.push_back(Customer(3, "Omar", 300));
    customers[0].setBalance(750);
    print("customers", customers);
    customers.pop_back();
    print("after pop", customers);

    cout << "--- errors ---\n";
    try {
        cout << customers[10] << '\n';
    } catch (const out_of_range& e) {
        cout << e.what() << '\n';
    }
    customers.clear();
    try {
        customers.pop_back();
    } catch (const out_of_range& e) {
        cout << e.what() << '\n';
    }

    return 0;
}