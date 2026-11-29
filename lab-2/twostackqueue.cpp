#include <iostream>
#include <stack>
#include <stdexcept>
#include <string>
using namespace std;

class TwoStackQueue {
private:
    stack<int> inStack;   // newest elements
    stack<int> outStack;  // oldest elements

    // Helper: move elements from inStack to outStack when needed
    void transfer() {
        // TODO
        if (!outStack.empty()) return;
        while (!inStack.empty()) {
            outStack.push(inStack.top());
            inStack.pop();
        }
    }

public:
    // Add at the rear
    void enqueue(int value) {
        inStack.push(value);
    }

    // Remove from the front. Throw underflow_error if empty
    void dequeue() {
        transfer();
        if (outStack.empty()) throw underflow_error("dequeue on empty queue");
        outStack.pop();
    }

    // Return the front element. Throw underflow_error if empty
    int front() {
        transfer();
        if (outStack.empty()) throw underflow_error("dequeue on empty queue");
        return outStack.top();
    }

    bool empty() const {
        return inStack.empty() && outStack.empty();
    }

    int size() const {
        return static_cast<int>(inStack.size() + outStack.size());
    }
};

// ---------- Tests ----------
int failures = 0;

void check(bool condition, const string& name) {
    cout << (condition ? "PASS  " : "FAIL  ") << name << '\n';
    if (!condition) ++failures;
}

template <typename F>
bool throwsUnderflow(F action) {
    try {
        action();
    } catch (const underflow_error&) {
        return true;
    }
    return false;
}

int main() {
    TwoStackQueue q;

    check(q.empty(), "new queue is empty");
    check(q.size() == 0, "new queue has size 0");
    check(throwsUnderflow([&] { q.dequeue(); }), "dequeue on empty throws");
    check(throwsUnderflow([&] { q.front(); }), "front on empty throws");

    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    check(!q.empty(), "not empty after enqueue");
    check(q.size() == 3, "size is 3");
    check(q.front() == 1, "front is 1");

    q.dequeue();
    check(q.front() == 2, "front is 2 after dequeue");

    q.enqueue(4);  // enqueue while outStack still has elements
    check(q.size() == 3, "size is 3 across both stacks");
    check(q.front() == 2, "front is still 2");

    q.dequeue();
    check(q.front() == 3, "front is 3");
    q.dequeue();
    check(q.front() == 4, "front is 4");
    q.dequeue();
    check(q.empty() && q.size() == 0, "empty after removing everything");

    q.enqueue(5);
    check(q.front() == 5, "works after being emptied");

    cout << '\n' << (failures == 0 ? "All tests passed" : to_string(failures) + " test(s) failed") << '\n';
    return failures == 0 ? 0 : 1;
}