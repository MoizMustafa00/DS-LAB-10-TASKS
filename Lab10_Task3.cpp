#include <iostream>
using namespace std;

const int SIZE = 13;
const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

class HashTable {
    int keys[SIZE];
    int status[SIZE];
    int collisions;

    int h1(int key) { return key % SIZE; }
    int h2(int key) { return 7 - (key % 7); }
    int probe(int key, int i) { return (h1(key) + i * h2(key)) % SIZE; }

    int find(int key) {
        for (int i = 0; i < SIZE; i++) {
            int index = probe(key, i);
            if (status[index] == EMPTY) return -1;
            if (status[index] == OCCUPIED && keys[index] == key) return index;
        }
        return -1;
    }

public:
    HashTable() : collisions(0) {
        for (int i = 0; i < SIZE; i++) status[i] = EMPTY;
    }

    void insert(int key) {
        if (find(key) != -1) {
            cout << "Patient " << key << " already exists. Not inserted.\n";
            return;
        }
        for (int i = 0; i < SIZE; i++) {
            int index = probe(key, i);
            if (status[index] != OCCUPIED) {
                keys[index] = key;
                status[index] = OCCUPIED;
                cout << "Inserted " << key << " at index " << index << "\n";
                return;
            }
            collisions++;
        }
        cout << "No available position for " << key << "\n";
    }

    void search(int key) {
        int index = find(key);
        if (index != -1) cout << "Patient " << key << " found at index " << index << "\n";
        else cout << "Patient " << key << " not found.\n";
    }

    void remove(int key) {
        int index = find(key);
        if (index == -1) {
            cout << "Cannot remove " << key << ": not found.\n";
            return;
        }
        status[index] = DELETED;
        cout << "Removed " << key << " from index " << index << "\n";
    }

    void display() {
        cout << "\nIndex\tStatus\t\tPatient ID\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (status[i] == OCCUPIED) cout << "OCCUPIED\t" << keys[i] << "\n";
            else if (status[i] == DELETED) cout << "DELETED\t\t-\n";
            else cout << "EMPTY\t\t-\n";
        }
        cout << "Total collisions: " << collisions << "\n";
    }
};

int main() {
    HashTable ht;
    int ids[] = {18, 31, 44, 57, 70, 83, 96, 109};
    for (int i = 0; i < 8; i++) ht.insert(ids[i]);

    ht.search(83);
    ht.search(120);
    ht.remove(44);
    ht.insert(135);
    ht.search(135);
    ht.search(44);
    ht.insert(148);
    ht.insert(83);
    ht.remove(57);
    ht.display();
    return 0;
}
