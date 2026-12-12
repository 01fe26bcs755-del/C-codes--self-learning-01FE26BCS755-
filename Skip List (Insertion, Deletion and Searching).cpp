#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_LEVEL = 4;

struct Node {
    int key;
    Node* forward[MAX_LEVEL + 1];

    Node(int value) {
        key = value;
        for (int i = 0; i <= MAX_LEVEL; i++)
            forward[i] = nullptr;
    }
};

class SkipList {
private:
    Node* head;
    int level;

    int randomLevel() {
        int newLevel = 0;

        while ((rand() % 2) && newLevel < MAX_LEVEL)
            newLevel++;

        return newLevel;
    }

public:
    SkipList() {
        level = 0;
        head = new Node(-1);
    }

    void insert(int key) {
        Node* update[MAX_LEVEL + 1];
        Node* current = head;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] != nullptr &&
                   current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }

        current = current->forward[0];

        if (current != nullptr && current->key == key) {
            cout << key << " already exists.\n";
            return;
        }

        int newLevel = randomLevel();

        if (newLevel > level) {
            for (int i = level + 1; i <= newLevel; i++)
                update[i] = head;

            level = newLevel;
        }

        Node* newNode = new Node(key);

        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }

        cout << key << " inserted successfully.\n";
    }

    void search(int key) {
        Node* current = head;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] != nullptr &&
                   current->forward[i]->key < key) {
                current = current->forward[i];
            }
        }

        current = current->forward[0];

        if (current != nullptr && current->key == key)
            cout << key << " found in Skip List.\n";
        else
            cout << key << " not found in Skip List.\n";
    }

    void deleteNode(int key) {
        Node* update[MAX_LEVEL + 1];
        Node* current = head;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] != nullptr &&
                   current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }

        current = current->forward[0];

        if (current == nullptr || current->key != key) {
            cout << key << " not found. Cannot delete.\n";
            return;
        }

        for (int i = 0; i <= level; i++) {
            if (update[i]->forward[i] != current)
                break;

            update[i]->forward[i] = current->forward[i];
        }

        delete current;

        while (level > 0 && head->forward[level] == nullptr)
            level--;

        cout << key << " deleted successfully.\n";
    }

    void display() {
        cout << "Skip List: ";

        Node* current = head->forward[0];

        while (current != nullptr) {
            cout << current->key << " ";
            current = current->forward[0];
        }

        cout << endl;
    }

    ~SkipList() {
        Node* current = head;

        while (current != nullptr) {
            Node* next = current->forward[0];
            delete current;
            current = next;
        }
    }
};

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    SkipList list;
    int choice, value;

    do {
        cout << "\n--- Skip List Operations ---\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Display\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                list.insert(value);
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> value;
                list.search(value);
                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                list.deleteNode(value);
                break;

            case 4:
                list.display();
                break;

            case 5:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 5);

    return 0;
}
