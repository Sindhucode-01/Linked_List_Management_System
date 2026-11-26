#include <iostream>
using namespace std;

class SinglyLinkedList {
private:
    struct Node {
        int data;
        Node* next;

        explicit Node(int value) : data(value), next(nullptr) {}
    };

    Node* head;

public:
    SinglyLinkedList();
    ~SinglyLinkedList();

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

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

    void display() const;

    int count() const;
    bool maximum(int& result) const;
    bool minimum(int& result) const;
    bool middle(int& result) const;

    void reverse();
    void sortList();
    void removeDuplicates();
};

// Constructor
SinglyLinkedList::SinglyLinkedList() : head(nullptr) {}

// Destructor
SinglyLinkedList::~SinglyLinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// Insert at beginning
void SinglyLinkedList::insertBeginning(int value) {
    Node* node = new Node(value);

    node->next = head;
    head = node;
}

// Insert at end
void SinglyLinkedList::insertEnd(int value) {
    Node* node = new Node(value);

    if (!head) {
        head = node;
        return;
    }

    Node* current = head;

    while (current->next)
        current = current->next;

    current->next = node;
}

// Insert at a specific position
bool SinglyLinkedList::insertAt(int value, int position) {
    if (position < 1)
        return false;

    if (position == 1) {
        insertBeginning(value);
        return true;
    }

    Node* current = head;

    for (int i = 1; current && i < position - 1; ++i)
        current = current->next;

    if (!current)
        return false;

    Node* node = new Node(value);

    node->next = current->next;
    current->next = node;

    return true;
}

// Insert after a given value
bool SinglyLinkedList::insertAfter(int target, int value) {
    Node* current = head;

    while (current && current->data != target)
        current = current->next;

    if (!current)
        return false;

    Node* node = new Node(value);

    node->next = current->next;
    current->next = node;

    return true;
}

// Insert before a given value
bool SinglyLinkedList::insertBefore(int target, int value) {
    if (!head)
        return false;

    if (head->data == target) {
        insertBeginning(value);
        return true;
    }

    Node* current = head;

    while (current->next && current->next->data != target)
        current = current->next;

    if (!current->next)
        return false;

    Node* node = new Node(value);

    node->next = current->next;
    current->next = node;

    return true;
}

// Delete from beginning
bool SinglyLinkedList::deleteBeginning() {
    if (!head)
        return false;

    Node* temp = head;

    head = head->next;

    delete temp;

    return true;
}

// Delete from end
bool SinglyLinkedList::deleteEnd() {
    if (!head)
        return false;

    if (!head->next) {
        delete head;
        head = nullptr;
        return true;
    }

    Node* current = head;

    while (current->next->next)
        current = current->next;

    delete current->next;

    current->next = nullptr;

    return true;
}

// Delete from a specific position
bool SinglyLinkedList::deleteAt(int position) {
    if (position < 1 || !head)
        return false;

    if (position == 1)
        return deleteBeginning();

    Node* current = head;

    for (int i = 1; current->next && i < position - 1; ++i)
        current = current->next;

    if (!current->next)
        return false;

    Node* temp = current->next;

    current->next = temp->next;

    delete temp;

    return true;
}

// Delete by value
bool SinglyLinkedList::deleteValue(int value) {
    if (!head)
        return false;

    if (head->data == value)
        return deleteBeginning();

    Node* current = head;

    while (current->next && current->next->data != value)
        current = current->next;

    if (!current->next)
        return false;

    Node* temp = current->next;

    current->next = temp->next;

    delete temp;

    return true;
}

// Search for an element
bool SinglyLinkedList::search(int value) const {
    for (Node* current = head; current; current = current->next) {
        if (current->data == value)
            return true;
    }

    return false;
}

// Update an element
bool SinglyLinkedList::update(int oldValue, int newValue) {
    for (Node* current = head; current; current = current->next) {
        if (current->data == oldValue) {
            current->data = newValue;
            return true;
        }
    }

    return false;
}

// Display the linked list
void SinglyLinkedList::display() const {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }

    cout << "NULL";

    for (Node* current = head; current; current = current->next)
        cout << " -> " << current->data;

    cout << " -> NULL\n";
}

// Count total nodes
int SinglyLinkedList::count() const {
    int total = 0;

    for (Node* current = head; current; current = current->next)
        ++total;

    return total;
}

// Find maximum element
bool SinglyLinkedList::maximum(int& result) const {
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
bool SinglyLinkedList::minimum(int& result) const {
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
bool SinglyLinkedList::middle(int& result) const {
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

// Reverse the linked list
void SinglyLinkedList::reverse() {
    Node* previous = nullptr;
    Node* current = head;

    while (current) {
        Node* nextNode = current->next;

        current->next = previous;

        previous = current;
        current = nextNode;
    }

    head = previous;
}

// Sort the linked list using Bubble Sort
void SinglyLinkedList::sortList() {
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
void SinglyLinkedList::removeDuplicates() {
    for (Node* current = head; current; current = current->next) {
        Node* runner = current;

        while (runner->next) {
            if (runner->next->data == current->data) {
                Node* duplicate = runner->next;

                runner->next = duplicate->next;

                delete duplicate;
            }
            else {
                runner = runner->next;
            }
        }
    }
}
