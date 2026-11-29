#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

class LinkedQueue {
private:
    struct Node {
        int data;
        Node* next;
    };

    Node* frontPtr = nullptr;
    Node* rearPtr = nullptr;
    int count = 0;

public:
    LinkedQueue() = default;

    ~LinkedQueue() { clear(); }

    // Copying policy
    LinkedQueue(const LinkedQueue& other) : LinkedQueue() {
        for (const Node* cur = other.frontPtr; cur != nullptr; cur = cur->next) {
            enqueue(cur->data);
        }
    }

    // Copy-and-swap
    LinkedQueue& operator=(const LinkedQueue& other) {
        LinkedQueue temp(other);
        swap(frontPtr, temp.frontPtr);
        swap(rearPtr, temp.rearPtr);
        return *this;
    }

    // Add at the rear: O(1)
    void enqueue(int value) {
        Node* node = new Node{value, nullptr};
        if (empty()) {
            frontPtr = node;
        } else {
            rearPtr->next = node;
        }
        rearPtr = node;
        ++count;
    }

    // Remove from the front: O(1)
    void dequeue() {
        if (empty()) throw underflow_error("dequeue on empty queue");

        Node* old = frontPtr;
        frontPtr = old->next;
        if (frontPtr == nullptr) rearPtr = nullptr;  // removed the final node
        delete old;
        --count;
    }

    int front() const {
        if (empty()) throw underflow_error("front of empty queue");
        return frontPtr->data;
    }

    int back() const {
        if (empty()) throw underflow_error("back of empty queue");
        return rearPtr->data;
    }

    bool empty() const { return frontPtr == nullptr; }
    int size() const { return count; }

    // Delete all nodes: O(n)
    void clear() {
        while (!empty()) dequeue();
    }
};

void print(const char* name, const LinkedQueue& q) {
    cout << name << " -> size: " << q.size();
    if (!q.empty()) cout << ", front: " << q.front() << ", back: " << q.back();
    cout << '\n';
}

int main() {
    LinkedQueue q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    print("q", q);

    LinkedQueue copy = q;      // copy constructor
    copy.dequeue();
    copy.enqueue(40);
    print("copy", copy);
    print("q", q);             // unchanged

    LinkedQueue other;
    other.enqueue(1);
    other = q;                 // copy assignment
    LinkedQueue& alias = other;
    other = alias;             // self-assignment
    print("other", other);

    q.dequeue();
    q.dequeue();
    q.dequeue();               // removes the final node
    print("q", q);

    try {
        q.dequeue();
    } catch (const underflow_error& e) {
        cout << "error: " << e.what() << '\n';
    }

    q.enqueue(50);             // works after being emptied
    print("q", q);

    q.clear();
    print("q", q);
}  // destructors free the remaining nodes