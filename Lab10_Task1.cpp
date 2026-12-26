#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

class Node {
public:
	int appNo;
    string name;
    Node* next;
};

class HashTable {
    Node* table[SIZE];

    int hashFn(int key) { return key % SIZE; }

    Node* find(int key) {
        Node* cur = table[hashFn(key)];
        while (cur != NULL && cur->appNo != key)
            cur = cur->next;
        return cur;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = NULL;
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            while (table[i] != NULL) {
                Node* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(int key, string name) {
        if (find(key) != NULL) {
            cout << "Application " << key << " already exists.\n";
            return;
        }
        Node* node = new Node{key, name, NULL};
        int index = hashFn(key);
        if (table[index] == NULL) {
            table[index] = node;
        } else {
            Node* cur = table[index];
            while (cur->next != NULL) cur = cur->next;
            cur->next = node;
        }
        cout << "Inserted " << key << " (" << name << ") at index " << index << "\n";
    }

    void search(int key) {
        Node* node = find(key);
        if (node != NULL)
            cout << "Found: Application No. " << node->appNo << ", Name: " << node->name << "\n";
        else
            cout << "Application " << key << " not found.\n";
    }

    void remove(int key) {
        int index = hashFn(key);
        Node* cur = table[index];
        Node* prev = NULL;
        while (cur != NULL && cur->appNo != key) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL) {
            cout << "Cannot remove " << key << ": not found.\n";
            return;
        }
        if (prev == NULL) table[index] = cur->next;
        else prev->next = cur->next;
        delete cur;
        cout << "Removed application " << key << "\n";
    }

    void display() {
        cout << "\n--- Hash Table ---\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << ": ";
            for (Node* cur = table[i]; cur != NULL; cur = cur->next)
                cout << "[" << cur->appNo << ", " << cur->name << "] -> ";
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable ht;
    int ids[] = {27, 37, 17, 42, 52, 62, 34, 44, 54, 24};
    string names[] = {"Ali", "Sara", "Ahmed", "Hina", "Zain",
                      "Ayesha", "Usman", "Fatima", "Hamza", "Maryam"};
    for (int i = 0; i < 10; i++) ht.insert(ids[i], names[i]);

    cout << "\n";
    ht.search(62);
    ht.search(72);
    ht.remove(27);
    ht.remove(54);
    ht.insert(47, "Daniyal");
    cout << "\n";
    ht.search(37);
    ht.search(54);
    ht.search(47);
    ht.display();
    return 0;
}
