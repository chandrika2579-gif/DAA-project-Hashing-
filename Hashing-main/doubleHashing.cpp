#include <iostream>
using namespace std;

const int SIZE = 17;     // prime size for better hashing
const int EMPTY = -1;
const int DELETED = -2;

// tables
int tableQP[SIZE];
int tableDH[SIZE];

// collision counters
int collisionsQP = 0;
int collisionsDH = 0;

// ------------------- HASH FUNCTIONS -------------------
int h1(int key) {
    return key % SIZE;
}

int h2(int key) {
    return 1 + (key % (SIZE - 1));
}

// ---------------- QUADRATIC PROBING --------------------
void insertQP(int key) {
    for (int i = 0; i < SIZE; i++) {
        int index = (h1(key) + i * i) % SIZE;

        if (tableQP[index] == EMPTY || tableQP[index] == DELETED) {
            if (i > 0) collisionsQP += i;
            tableQP[index] = key;
            cout << "Inserted (QP) at index " << index << endl;
            return;
        }
    }
    cout << "QP Table Full! Cannot insert.\n";
}

int searchQP(int key) {
    for (int i = 0; i < SIZE; i++) {
        int index = (h1(key) + i * i) % SIZE;

        if (tableQP[index] == EMPTY)
            return -1;

        if (tableQP[index] == key)
            return index;
    }
    return -1;
}

void deleteQP(int key) {
    int pos = searchQP(key);
    if (pos != -1) {
        tableQP[pos] = DELETED;
        cout << "Deleted (QP) from index " << pos << endl;
    } else {
        cout << "Key not found in QP table.\n";
    }
}

// ---------------- DOUBLE HASHING --------------------
void insertDH(int key) {
    int base = h1(key);
    int step = h2(key);

    for (int i = 0; i < SIZE; i++) {
        int index = (base + i * step) % SIZE;

        if (tableDH[index] == EMPTY || tableDH[index] == DELETED) {
            if (i > 0) collisionsDH += i;
            tableDH[index] = key;
            cout << "Inserted (DH) at index " << index << endl;
            return;
        }
    }
    cout << "DH Table Full! Cannot insert.\n";
}

int searchDH(int key) {
    int base = h1(key);
    int step = h2(key);

    for (int i = 0; i < SIZE; i++) {
        int index = (base + i * step) % SIZE;

        if (tableDH[index] == EMPTY)
            return -1;

        if (tableDH[index] == key)
            return index;
    }
    return -1;
}

void deleteDH(int key) {
    int pos = searchDH(key);
    if (pos != -1) {
        tableDH[pos] = DELETED;
        cout << "Deleted (DH) from index " << pos << endl;
    } else {
        cout << "Key not found in DH table.\n";
    }
}

// ---------------- DISPLAY FUNCTION --------------------
void printTable(int arr[]) {
    cout << "\nIndex\tValue\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i << "\t";
        if (arr[i] == EMPTY) cout << "EMPTY";
        else if (arr[i] == DELETED) cout << "DELETED";
        else cout << arr[i];
        cout << endl;
    }
}

// ----------------------------- MAIN -----------------------------
int main() {
    // initialize
    for (int i = 0; i < SIZE; i++) {
        tableQP[i] = EMPTY;
        tableDH[i] = EMPTY;
    }

    int choice, method, key;

    while (true) {
        cout << "\n===== HASHING MENU =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Display Tables\n";
        cout << "5. Show Collisions\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 6) break;

        cout << "\nChoose method: 1) Quadratic Probing  2) Double Hashing: ";
        cin >> method;

        if (choice == 1 || choice == 2 || choice == 3) {
            cout << "Enter key: ";
            cin >> key;
        }

        switch (choice) {
            case 1:
                if (method == 1) insertQP(key);
                else insertDH(key);
                break;

            case 2:
                if (method == 1) {
                    int pos = searchQP(key);
                    if (pos == -1) cout << "Not found.\n";
                    else cout << "Found at index " << pos << endl;
                } else {
                    int pos = searchDH(key);
                    if (pos == -1) cout << "Not found.\n";
                    else cout << "Found at index " << pos << endl;
                }
                break;

            case 3:
                if (method == 1) deleteQP(key);
                else deleteDH(key);
                break;

            case 4:
                cout << "\n--- Quadratic Probing Table ---";
                printTable(tableQP);
                cout << "\n--- Double Hashing Table ---";
                printTable(tableDH);
                break;

            case 5:
                cout << "\nQP Collisions = " << collisionsQP;
                cout << "\nDH Collisions = " << collisionsDH << endl;
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }

    return 0;
}

