#include <iostream>
#include <limits>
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

class DoublyLinkedList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        explicit Node(int value) : data(value), prev(nullptr), next(nullptr) {}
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

int readInt(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value)
            return value;

        cout << "Invalid input. Please enter an integer.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void showCommonOperations() {
    cout << "\n1. Insert at beginning"
         << "\n2. Insert at end"
         << "\n3. Insert at position"
         << "\n4. Insert after a value"
         << "\n5. Insert before a value"
         << "\n6. Delete beginning"
         << "\n7. Delete end"
         << "\n8. Delete at position"
         << "\n9. Delete by value"
         << "\n10. Search"
         << "\n11. Update"
         << "\n12. Display"
         << "\n13. Count nodes"
         << "\n14. Find maximum"
         << "\n15. Find minimum"
         << "\n16. Find middle"
         << "\n17. Reverse"
         << "\n18. Sort (ascending)"
         << "\n19. Remove duplicates"
         << "\n0. Back to main menu\n";
}

void runSinglyMenu(SinglyLinkedList& list) {
    int choice;

    do {
        cout << "\n========== SINGLY LINKED LIST ==========\n";

        showCommonOperations();

        choice = readInt("Enter choice: ");

        int value, target, position, result;

        switch (choice) {
            case 1:
                value = readInt("Enter value: ");
                list.insertBeginning(value);
                cout << "Node inserted at beginning.\n";
                break;

            case 2:
                value = readInt("Enter value: ");
                list.insertEnd(value);
                cout << "Node inserted at end.\n";
                break;

            case 3:
                value = readInt("Enter value: ");
                position = readInt("Enter position (1-based): ");

                cout << (list.insertAt(value, position)
                    ? "Node inserted.\n"
                    : "Invalid position.\n");
                break;

            case 4:
                target = readInt("Insert after which value? ");
                value = readInt("Enter new value: ");

                cout << (list.insertAfter(target, value)
                    ? "Node inserted.\n"
                    : "Target value not found.\n");
                break;

            case 5:
                target = readInt("Insert before which value? ");
                value = readInt("Enter new value: ");

                cout << (list.insertBefore(target, value)
                    ? "Node inserted.\n"
                    : "Target value not found.\n");
                break;

            case 6:
                cout << (list.deleteBeginning()
                    ? "First node deleted.\n"
                    : "List is empty.\n");
                break;

            case 7:
                cout << (list.deleteEnd()
                    ? "Last node deleted.\n"
                    : "List is empty.\n");
                break;

            case 8:
                position = readInt("Enter position (1-based): ");

                cout << (list.deleteAt(position)
                    ? "Node deleted.\n"
                    : "Invalid position or empty list.\n");
                break;

            case 9:
                value = readInt("Enter value to delete: ");

                cout << (list.deleteValue(value)
                    ? "First matching node deleted.\n"
                    : "Value not found.\n");
                break;

            case 10:
                value = readInt("Enter value to search: ");

                cout << (list.search(value)
                    ? "Value found.\n"
                    : "Value not found.\n");
                break;

            case 11:
                target = readInt("Enter existing value: ");
                value = readInt("Enter replacement value: ");

                cout << (list.update(target, value)
                    ? "First matching value updated.\n"
                    : "Value not found.\n");
                break;

            case 12:
                list.display();
                break;

            case 13:
                cout << "Total nodes: " << list.count() << '\n';
                break;

            case 14:
                if (list.maximum(result))
                    cout << "Maximum: " << result << '\n';
                else
                    cout << "List is empty.\n";
                break;

            case 15:
                if (list.minimum(result))
                    cout << "Minimum: " << result << '\n';
                else
                    cout << "List is empty.\n";
                break;

            case 16:
                if (list.middle(result))
                    cout << "Middle element: " << result << '\n';
                else
                    cout << "List is empty.\n";
                break;

            case 17:
                list.reverse();
                cout << "List reversed.\n";
                break;

            case 18:
                list.sortList();
                cout << "List sorted in ascending order.\n";
                break;

            case 19:
                list.removeDuplicates();
                cout << "Duplicate values removed.\n";
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}

void runDoublyMenu(DoublyLinkedList& list) {
    int choice;

    do {
        cout << "\n========== DOUBLY LINKED LIST ==========\n";

        showCommonOperations();

        cout << "20. Display backward\n";

        choice = readInt("Enter choice: ");

        int value, target, position, result;

        switch (choice) {
            case 1:
                value = readInt("Enter value: ");
                list.insertBeginning(value);
                cout << "Node inserted at beginning.\n";
                break;

            case 2:
                value = readInt("Enter value: ");
                list.insertEnd(value);
                cout << "Node inserted at end.\n";
                break;

            case 3:
                value = readInt("Enter value: ");
                position = readInt("Enter position (1-based): ");

                cout << (list.insertAt(value, position)
                    ? "Node inserted.\n"
                    : "Invalid position.\n");
                break;

            case 4:
                target = readInt("Insert after which value? ");
                value = readInt("Enter new value: ");

                cout << (list.insertAfter(target, value)
                    ? "Node inserted.\n"
                    : "Target value not found.\n");
                break;

            case 5:
                target = readInt("Insert before which value? ");
                value = readInt("Enter new value: ");

                cout << (list.insertBefore(target, value)
                    ? "Node inserted.\n"
                    : "Target value not found.\n");
                break;

            case 6:
                cout << (list.deleteBeginning()
                    ? "First node deleted.\n"
                    : "List is empty.\n");
                break;

            case 7:
                cout << (list.deleteEnd()
                    ? "Last node deleted.\n"
                    : "List is empty.\n");
                break;

            case 8:
                position = readInt("Enter position (1-based): ");

                cout << (list.deleteAt(position)
                    ? "Node deleted.\n"
                    : "Invalid position or empty list.\n");
                break;

            case 9:
                value = readInt("Enter value to delete: ");

                cout << (list.deleteValue(value)
                    ? "First matching node deleted.\n"
                    : "Value not found.\n");
                break;

            case 10:
                value = readInt("Enter value to search: ");

                cout << (list.search(value)
                    ? "Value found.\n"
                    : "Value not found.\n");
                break;

            case 11:
                target = readInt("Enter existing value: ");
                value = readInt("Enter replacement value: ");

                cout << (list.update(target, value)
                    ? "First matching value updated.\n"
                    : "Value not found.\n");
                break;

            case 12:
                list.displayForward();
                break;

            case 13:
                cout << "Total nodes: " << list.count() << '\n';
                break;

            case 14:
                if (list.maximum(result))
                    cout << "Maximum: " << result << '\n';
                else
                    cout << "List is empty.\n";
                break;

            case 15:
                if (list.minimum(result))
                    cout << "Minimum: " << result << '\n';
                else
                    cout << "List is empty.\n";
                break;

            case 16:
                if (list.middle(result))
                    cout << "Middle element: " << result << '\n';
                else
                    cout << "List is empty.\n";
                break;

            case 17:
                list.reverse();
                cout << "List reversed.\n";
                break;

            case 18:
                list.sortList();
                cout << "List sorted in ascending order.\n";
                break;

            case 19:
                list.removeDuplicates();
                cout << "Duplicate values removed.\n";
                break;

            case 20:
                list.displayBackward();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}

void compareLists() {
    cout << "\n========== SINGLY vs DOUBLY LINKED LIST ==========\n"
         << "Singly Linked List:\n"
         << "- Each node stores data and a pointer to the next node.\n"
         << "- Traversal is possible only in the forward direction.\n"
         << "- Uses less pointer memory per node.\n\n"
         << "Doubly Linked List:\n"
         << "- Each node stores data and pointers to the previous and next nodes.\n"
         << "- Traversal is possible in both forward and backward directions.\n"
         << "- Uses extra pointer memory per node.\n";
}

int main() {
    SinglyLinkedList singlyList;
    DoublyLinkedList doublyList;

    int choice;

    do {
        cout << "\n========== LINKED LIST MANAGEMENT SYSTEM ==========\n"
             << "1. Singly Linked List\n"
             << "2. Doubly Linked List\n"
             << "3. Compare Linked Lists\n"
             << "0. Exit\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1:
                runSinglyMenu(singlyList);
                break;

            case 2:
                runDoublyMenu(doublyList);
                break;

            case 3:
                compareLists();
                break;

            case 0:
                cout << "Thank you for using the Linked List Management System.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
