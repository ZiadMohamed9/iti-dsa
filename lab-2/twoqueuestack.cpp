#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
using namespace std;

class TwoQueueStack {
private:
    queue<int> mainQ;
    queue<int> tempQ;

public:
    // Add at the top
    void push(int value) {
        tempQ.push(value);
        while (!mainQ.empty()) {
            tempQ.push(mainQ.front());
            mainQ.pop();
        }
        mainQ.swap(tempQ);
    }

    // Remove from the top. Throw underflow_error if empty
    void pop() {
        if (empty()) throw underflow_error("pop on empty stack");
        mainQ.pop();
    }

    // Return the top element. Throw underflow_error if empty
    int top() {
        if (empty()) throw underflow_error("pop on empty stack");
        return mainQ.front();
    }

    bool empty() const {
        return mainQ.empty();
    }

    int size() const {
        return static_cast<int>(mainQ.size());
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
    TwoQueueStack s;

    check(s.empty(), "new stack is empty");
    check(s.size() == 0, "new stack has size 0");
    check(throwsUnderflow([&] { s.pop(); }), "pop on empty throws");
    check(throwsUnderflow([&] { s.top(); }), "top on empty throws");

    s.push(1);
    s.push(2);
    s.push(3);
    check(!s.empty(), "not empty after push");
    check(s.size() == 3, "size is 3");
    check(s.top() == 3, "top is 3");
    check(s.top() == 3 && s.size() == 3, "top does not remove");

    s.pop();
    check(s.top() == 2, "top is 2 after pop");

    s.push(4);  // push after a pop
    check(s.size() == 3, "size is 3 again");
    check(s.top() == 4, "top is 4");

    s.pop();
    check(s.top() == 2, "top is 2");
    s.pop();
    check(s.top() == 1, "top is 1");
    s.pop();
    check(s.empty() && s.size() == 0, "empty after removing everything");

    s.push(5);
    check(s.top() == 5, "works after being emptied");

    cout << '\n' << (failures == 0 ? "All tests passed" : to_string(failures) + " test(s) failed") << '\n';
    return failures == 0 ? 0 : 1;
}