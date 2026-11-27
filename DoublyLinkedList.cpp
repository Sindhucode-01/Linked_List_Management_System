#include <iostream>
using namespace std;

class DoublyLinkedList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;

        explicit Node(int value)
            : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void insertBeginning(int value);
    void insertEnd(int value);
    bool insertAt(int value, int position);
    bool insertAfter(int target, int value);
    bool insertBefore(int target, int value);

    bool deleteBeginning();
    bool deleteEnd();
    bool deleteAt(int position);
    bool deleteValue(int value);

    bool search(int value) const;
    bool update(int oldValue, int newValue);

    void displayForward() const;
    void displayBackward() const;

    int count() const;
    bool maximum(int& result) const;
    bool minimum(int& result) const;
    bool middle(int& result) const;

    void reverse();
    void sortList();
    void removeDuplicates();
};

// Constructor
DoublyLinkedList::DoublyLinkedList()
    : head(nullptr), tail(nullptr) {}

// Destructor
DoublyLinkedList::~DoublyLinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = nullptr;
}

// Insert at beginning
void DoublyLinkedList::insertBeginning(int value) {
    Node* node = new Node(value);

    if (!head) {
        head = tail = node;
        return;
    }

    node->next = head;
    head->prev = node;
    head = node;
}

// Insert at end
void DoublyLinkedList::insertEnd(int value) {
    Node* node = new Node(value);

    if (!tail) {
        head = tail = node;
        return;
    }

    node->prev = tail;
    tail->next = node;
    tail = node;
}

// Insert at a specific position
bool DoublyLinkedList::insertAt(int value, int position) {
    if (position < 1)
        return false;

    if (position == 1) {
        insertBeginning(value);
        return true;
    }

    if (position == count() + 1) {
        insertEnd(value);
        return true;
    }

    Node* current = head;

    for (int i = 1; current && i < position; ++i)
        current = current->next;

    if (!current)
        return false;

    Node* node = new Node(value);

    node->prev = current->prev;
    node->next = current;

    current->prev->next = node;
    current->prev = node;

    return true;
}

// Insert after a given value
bool DoublyLinkedList::insertAfter(int target, int value) {
    Node* current = head;

    while (current && current->data != target)
        current = current->next;

    if (!current)
        return false;

    if (current == tail) {
        insertEnd(value);
        return true;
    }

    Node* node = new Node(value);

    node->prev = current;
    node->next = current->next;

    current->next->prev = node;
    current->next = node;

    return true;
}

// Insert before a given value
bool DoublyLinkedList::insertBefore(int target, int value) {
    Node* current = head;

    while (current && current->data != target)
        current = current->next;

    if (!current)
        return false;

    if (current == head) {
        insertBeginning(value);
        return true;
    }

    Node* node = new Node(value);

    node->next = current;
    node->prev = current->prev;

    current->prev->next = node;
    current->prev = node;

    return true;
}

// Delete from beginning
bool DoublyLinkedList::deleteBeginning() {
    if (!head)
        return false;

    Node* temp = head;

    head = head->next;

    if (head)
        head->prev = nullptr;
    else
        tail = nullptr;

    delete temp;

    return true;
}

// Delete from end
bool DoublyLinkedList::deleteEnd() {
    if (!tail)
        return false;

    Node* temp = tail;

    tail = tail->prev;

    if (tail)
        tail->next = nullptr;
    else
        head = nullptr;

    delete temp;

    return true;
}

// Delete from a specific position
bool DoublyLinkedList::deleteAt(int position) {
    if (position < 1 || !head)
        return false;

    if (position == 1)
        return deleteBeginning();

    if (position == count())
        return deleteEnd();

    Node* current = head;

    for (int i = 1; current && i < position; ++i)
        current = current->next;

    if (!current)
        return false;

    current->prev->next = current->next;
    current->next->prev = current->prev;

    delete current;

    return true;
}

// Delete by value
bool DoublyLinkedList::deleteValue(int value) {
    Node* current = head;

    while (current && current->data != value)
        current = current->next;

    if (!current)
        return false;

    if (current == head)
        return deleteBeginning();

    if (current == tail)
        return deleteEnd();

    current->prev->next = current->next;
    current->next->prev = current->prev;

    delete current;

    return true;
}

// Search for an element
bool DoublyLinkedList::search(int value) const {
    for (Node* current = head; current; current = current->next) {
        if (current->data == value)
            return true;
    }

    return false;
}

// Update an element
bool DoublyLinkedList::update(int oldValue, int newValue) {
    for (Node* current = head; current; current = current->next) {
        if (current->data == oldValue) {
            current->data = newValue;
            return true;
        }
    }

    return false;
}

// Display in forward direction
void DoublyLinkedList::displayForward() const {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }

    cout << "NULL";

    for (Node* current = head; current; current = current->next)
        cout << " <-> " << current->data;

    cout << " <-> NULL\n";
}

// Display in backward direction
void DoublyLinkedList::displayBackward() const {
    if (!tail) {
        cout << "List is empty.\n";
        return;
    }

    cout << "NULL";

    for (Node* current = tail; current; current = current->prev)
        cout << " <-> " << current->data;

    cout << " <-> NULL\n";
}

// Count total nodes
int DoublyLinkedList::count() const {
    int total = 0;

    for (Node* current = head; current; current = current->next)
        ++total;

    return total;
}

// Find maximum element
bool DoublyLinkedList::maximum(int& result) const {
    if (!head)
        return false;

    result = head->data;

    for (Node* current = head->next; current; current = current->next) {
        if (current->data > result)
            result = current->data;
    }

    return true;
}

// Find minimum element
bool DoublyLinkedList::minimum(int& result) const {
    if (!head)
        return false;

    result = head->data;

    for (Node* current = head->next; current; current = current->next) {
        if (current->data < result)
            result = current->data;
    }

    return true;
}

// Find middle element using slow and fast pointers
bool DoublyLinkedList::middle(int& result) const {
    if (!head)
        return false;

    Node* slow = head;
    Node* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // For an even-sized list, returns the second middle.
    result = slow->data;

    return true;
}

// Reverse the doubly linked list
void DoublyLinkedList::reverse() {
    Node* current = head;

    while (current) {
        Node* nextNode = current->next;

        current->next = current->prev;
        current->prev = nextNode;

        current = nextNode;
    }

    Node* temp = head;
    head = tail;
    tail = temp;
}

// Sort using Bubble Sort
void DoublyLinkedList::sortList() {
    if (!head || !head->next)
        return;

    bool swapped;

    do {
        swapped = false;

        Node* current = head;

        while (current->next) {
            if (current->data > current->next->data) {
                int temp = current->data;

                current->data = current->next->data;
                current->next->data = temp;

                swapped = true;
            }

            current = current->next;
        }

    } while (swapped);
}

// Remove duplicate elements
void DoublyLinkedList::removeDuplicates() {
    for (Node* current = head; current; current = current->next) {
        Node* runner = current->next;

        while (runner) {
            if (runner->data == current->data) {
                Node* duplicate = runner;

                runner = runner->next;

                if (duplicate->prev)
                    duplicate->prev->next = duplicate->next;

                if (duplicate->next)
                    duplicate->next->prev = duplicate->prev;

                if (duplicate == tail)
                    tail = duplicate->prev;

                delete duplicate;
            }
            else {
                runner = runner->next;
            }
        }
    }
}
