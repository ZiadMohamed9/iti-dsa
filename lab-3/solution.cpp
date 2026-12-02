#include <iostream>

struct Node {
    int data;
    Node* next;
    Node(int v) : data(v), next(nullptr) {}
};

void push(Node*& head, int v) {
    Node* n = new Node(v);
    if (!head) { head = n; return; }
    Node* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = n;
}

void printList(Node* head) {
    for (Node* c = head; c; c = c->next) std::cout << c->data << " ";
    std::cout << "\n";
}

void freeList(Node*& head) {
    while (head) {
        Node* t = head;
        head = head->next;
        delete t;
    }
}

// Insertion Sort on an array
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Move elements of arr[0..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Bubble Sort on linked list
void bubbleSort(Node* head) {
    if (!head) return;

    bool swapped;
    Node* last = nullptr;

    do {
        swapped = false;
        Node* cur = head;

        while (cur->next != last) {
            if (cur->data > cur->next->data) {
                std::swap(cur->data, cur->next->data);
                swapped = true;
            }
            cur = cur->next;
        }
        last = cur;
    } while (swapped);
}

// Selection Sort on linked list
void selectionSort(Node* head) {
    for (Node* i = head; i != nullptr; i = i->next) {
        Node* minNode = i;
        for (Node* j = i->next; j != nullptr; j = j->next) {
            if (j->data < minNode->data) {
                minNode = j;
            }
        }
        if (minNode != i) {
            std::swap(i->data, minNode->data);
        }
    }
}

// Binary search on linked list
Node* binarySearch(Node* head, int target) {
    Node* start = head;
    Node* end = nullptr;

    while (start != end) {
        Node* mid = start;
        Node* fast = start;

        // Find the middle node
        while (fast != end && fast->next != end) {
            mid = mid->next;
            fast = fast->next->next;
        }

        if (mid->data == target) {
            return mid; // Target found
        } else if (mid->data < target) {
            start = mid->next; // Search in the right half
        } else {
            end = mid; // Search in the left half
        }
    }
    return nullptr; // Target not found
}