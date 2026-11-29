#include <iostream>
#include <stdexcept>
using namespace std;

class LinkedStack {
private:
    struct Node {
        int data;
        Node* next;
    };

    Node* head = nullptr;

public:
    LinkedStack() = default;

    // Copy constructor
    LinkedStack(const LinkedStack& other) : LinkedStack() {
        if (other.isEmpty()) return;

        // Copy the first node
        head = new Node{other.head->data, nullptr};
        Node* tail = head;

        // Append the rest after it
        for (Node* cur = other.head->next; cur != nullptr; cur = cur->next) {
            tail->next = new Node{cur->data, nullptr};
            tail = tail->next;
        }
    }
    
    // Copy assignment
    LinkedStack& operator=(const LinkedStack& other) {
        LinkedStack temp(other);
        swap(head, temp.head);
        return *this;
    }

    ~LinkedStack() { clear(); }
    
    // Insert at head: O(1)
    void push(int value) {
        head = new Node{value, head};
    }

    // Remove from head and return its value: O(1)
    int pop() {
        if (isEmpty()) throw underflow_error("pop from empty stack");

        Node* old = head;
        int value = old->data;
        head = old->next;
        delete old;
        return value;
    }

    // Read the head without removing it: O(1)
    int top() const {
        if (isEmpty()) throw underflow_error("top of empty stack");
        return head->data;
    }

    bool isEmpty() const { return head == nullptr; }

    // Delete all nodes: O(n)
    void clear() {
        while (!isEmpty()) pop();
    }
};

int main() {
    LinkedStack s;
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "top: " << s.top() << '\n';     // 30
    cout << "pop: " << s.pop() << '\n';     // 30

    s.clear();
    cout << "empty: " << boolalpha << s.isEmpty() << '\n';  // true

    try {
        s.pop();
    } catch (const underflow_error& e) {
        cout << "error: " << e.what() << '\n';
    }

    s.push(40);  // still usable after clear()
    cout << "top: " << s.top() << '\n';     // 40

}  // destructor frees the remaining node