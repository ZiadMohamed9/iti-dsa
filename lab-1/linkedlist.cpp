#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

class DoublyLinkedList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        explicit Node(int d, Node* p = nullptr, Node* n = nullptr)
            : data(d), prev(p), next(n) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;             // last index is size - 1

    // First node holding data, or nullptr
    Node* getNodeUsingData(int data) const {
        Node* current = head;
        while (current != nullptr && current->data != data)
            current = current->next;
        return current;
    }

    // Node at a zero-based index, walking from the nearer end
    Node* getNodeUsingIndex(int index) const {
        if (index < 0 || index >= size)
            throw out_of_range("Index out of range");

        Node* current;
        if (index < size / 2) {
            current = head;
            for (int i = 0; i < index; ++i) current = current->next;
        } else {
            current = tail;
            for (int i = size - 1; i > index; --i) current = current->prev;
        }
        return current;
    }

public:
    DoublyLinkedList() = default;

    // Deep copy; delegating ensures cleanup if add() throws
    DoublyLinkedList(const DoublyLinkedList& other) : DoublyLinkedList() {
        for (Node* c = other.head; c != nullptr; c = c->next)
            add(c->data);
    }

    // Copy-and-swap: 'other' is already a deep copy
    DoublyLinkedList& operator=(DoublyLinkedList other) {
        swap(head, other.head);
        swap(tail, other.tail);
        swap(size, other.size);
        return *this;
    }

    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }

    // Append to the end
    void add(int data) {
        Node* node = new Node(data, tail);
        if (tail == nullptr) head = node;
        else tail->next = node;
        tail = node;
        ++size;
    }

    void display() const {
        for (Node* current = head; current != nullptr; current = current->next)
            cout << current->data << " <-> ";
        cout << "NULL\n";
    }

    // Walks the prev pointers from the tail
    void displayReverse() const {
        for (Node* current = tail; current != nullptr; current = current->prev)
            cout << current->data << " <-> ";
        cout << "NULL\n";
    }

    bool SearchNodeByData(int data) const {
        return getNodeUsingData(data) != nullptr;
    }

    // Removes the first match; returns false if not found
    bool removeNode(int data) {
        Node* target = getNodeUsingData(data);
        if (target == nullptr) return false;

        if (target->prev == nullptr) head = target->next;
        else target->prev->next = target->next;

        if (target->next == nullptr) tail = target->prev;
        else target->next->prev = target->prev;

        delete target;
        --size;
        return true;
    }

    // 1- Insert node after given node
    void InsertAfter(int data, int afterData) {
        Node* target = getNodeUsingData(afterData);
        if (target == nullptr) {
            cout << afterData << " not found\n";
            return;
        }
        Node* node = new Node(data, target, target->next);
        if (target->next == nullptr) tail = node;
        else target->next->prev = node;
        target->next = node;
        ++size;
    }

    // 2- Insert node before given node
    void InsertBefore(int data, int beforeData) {
        Node* target = getNodeUsingData(beforeData);
        if (target == nullptr) {
            cout << beforeData << " not found\n";
            return;
        }
        Node* node = new Node(data, target->prev, target);
        if (target->prev == nullptr) head = node;
        else target->prev->next = node;
        target->prev = node;
        ++size;
    }

    // 3- Number of nodes
    int GetCount() const {
        return size;
    }

    // 4.a- Data at index
    int GetDataByIndex(int index) const {
        return getNodeUsingIndex(index)->data;
    }

    // 4.b- mylist[i] (read and write)
    int& operator[](int index) {
        return getNodeUsingIndex(index)->data;
    }

    // mylist[i] on a const list (read only)
    const int& operator[](int index) const {
        return getNodeUsingIndex(index)->data;
    }
};

int main() {
    DoublyLinkedList mylist;
    mylist.add(10);
    mylist.add(20);
    mylist.add(30);
    mylist.display();

    mylist.InsertAfter(25, 20);
    mylist.InsertAfter(40, 30);   // after tail
    mylist.InsertBefore(5, 10);   // before head
    mylist.InsertBefore(15, 20);
    mylist.display();

    cout << "Count: " << mylist.GetCount() << '\n';
    cout << "GetDataByIndex(0): " << mylist.GetDataByIndex(0) << '\n';
    cout << "GetDataByIndex(2): " << mylist.GetDataByIndex(2) << '\n';
    cout << "mylist[1]: " << mylist[1] << '\n';

    mylist[1] = 11;
    cout << "Search 11: " << boolalpha << mylist.SearchNodeByData(11) << '\n';

    mylist.removeNode(5);         // head
    mylist.removeNode(40);        // tail
    mylist.removeNode(20);        // middle
    mylist.add(50);               // tail still valid
    mylist.display();
    mylist.displayReverse();

    try {
        cout << mylist[100] << '\n';
    } catch (const out_of_range& e) {
        cout << e.what() << '\n';
    }

    DoublyLinkedList copy = mylist;     // copy constructor
    DoublyLinkedList other;
    other.add(1);
    other = mylist;               // copy assignment
    other = other;                // self-assignment
    mylist[0] = 99;
    mylist.display();
    copy.display();
    other.add(60);                // tail is valid
    other.display();
    other.displayReverse();
    cout << "Counts: " << mylist.GetCount() << ' ' << copy.GetCount()
         << ' ' << other.GetCount() << '\n';
    for (int i = 0; i < other.GetCount(); ++i)
        cout << other[i] << ' ';
    cout << '\n';

    return 0;
}