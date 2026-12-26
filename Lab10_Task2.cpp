#include <iostream>
using namespace std;

const int SIZE = 11;
const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

class HashTable {
    int keys[SIZE];
    int status[SIZE];

    int probe(int key, int i) { return (key % SIZE + i * i) % SIZE; }

    int find(int key) {
        for (int i = 0; i < SIZE; i++) {
            int index = probe(key, i);
            if (status[index] == EMPTY) return -1;
            if (status[index] == OCCUPIED && keys[index] == key) return index;
        }
        return -1;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) status[i] = EMPTY;
    }

    void insert(int key) {
        if (find(key) != -1) {
            cout << "Code " << key << " already exists. Not inserted.\n";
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
        }
        cout << "No available position for " << key << "\n";
    }

    void search(int key) {
        int index = find(key);
        if (index != -1) cout << "Code " << key << " found at index " << index << "\n";
        else cout << "Code " << key << " not found.\n";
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
        cout << "\nIndex\tStatus\t\tCode\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (status[i] == OCCUPIED) cout << "OCCUPIED\t" << keys[i] << "\n";
            else if (status[i] == DELETED) cout << "DELETED\t\t-\n";
            else cout << "EMPTY\t\t-\n";
        }
    }
};

int main() {
    HashTable ht;
    int codes[] = {22, 33, 44, 55, 66, 77};
    for (int i = 0; i < 6; i++) ht.insert(codes[i]);

    ht.search(55);
    ht.search(77);
    ht.remove(33);
    ht.search(66);
    ht.insert(88);
    ht.insert(55);
    ht.remove(44);
    ht.insert(99);
    ht.display();
    return 0;
}
