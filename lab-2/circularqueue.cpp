#include <iostream>
#include <stdexcept>
using namespace std;

class CircularQueue {
private:
    static constexpr int CAPACITY = 5;

    int data[CAPACITY] = {};
    int frontIdx = -1;
    int rearIdx = -1;

public:
    // Add at the rear: O(1)
    void enqueue(int value) {
        if (full()) throw overflow_error("enqueue on full queue");
        if (empty()) frontIdx = 0;
        rearIdx = (rearIdx + 1) % CAPACITY;
        data[rearIdx] = value;
    }

    // Remove from the front: O(1), nothing shifts
    void dequeue() {
        if (empty()) throw underflow_error("dequeue on empty queue");
        if (frontIdx == rearIdx) {
            frontIdx = rearIdx = -1;  // removed the last element
        } else {
            frontIdx = (frontIdx + 1) % CAPACITY;
        }
    }

    int front() const {
        if (empty()) throw underflow_error("front of empty queue");
        return data[frontIdx];
    }

    int back() const {
        if (empty()) throw underflow_error("back of empty queue");
        return data[rearIdx];
    }

    bool empty() const { return frontIdx == -1; }
    bool full() const { return !empty() && (rearIdx + 1) % CAPACITY == frontIdx; }

    int size() const {
        if (empty()) return 0;
        return (rearIdx - frontIdx + CAPACITY) % CAPACITY + 1;
    }
};

int main() {
    CircularQueue q;
    for (int v = 1; v <= 5; ++v) q.enqueue(v * 10);

    cout << boolalpha;
    cout << "full: " << q.full() << ", size: " << q.size() << '\n';

    try {
        q.enqueue(60);
    } catch (const overflow_error& e) {
        cout << "error: " << e.what() << '\n';
    }

    q.dequeue();
    q.dequeue();
    q.enqueue(60);  // wraps to index 0
    q.enqueue(70);  // wraps to index 1
    cout << "front: " << q.front() << ", back: " << q.back() << '\n';

    while (!q.empty()) {
        cout << q.front() << ' ';
        q.dequeue();
    }
    cout << "\nempty: " << q.empty() << ", size: " << q.size() << '\n';

    try {
        q.dequeue();
    } catch (const underflow_error& e) {
        cout << "error: " << e.what() << '\n';
    }
}