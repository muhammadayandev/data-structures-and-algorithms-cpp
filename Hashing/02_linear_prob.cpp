
#include <iostream>
using namespace std;

class HashTable
{
    int* table;
    int size;

    const int EMPTY = -1;
    const int DELETED = -2;

public:

    // Constructor
    HashTable(int s)
    {
        size = s;

        table = new int[size];

        for(int i = 0; i < size; i++)
        {
            table[i] = EMPTY;
        }
    }

    // INSERT FUNCTION
    void insert(int key)
    {
        int index = key % size;
        int firstDeleted = -1;

        for(int i = 0; i < size; i++)
        {
            int newIndex = (index + i) % size;

            // Check duplicate
            if(table[newIndex] == key)
            {
                cout << "Duplicate key!" << endl;
                return;
            }

            // Remember first deleted position
            if(table[newIndex] == DELETED && firstDeleted == -1)
            {
                firstDeleted = newIndex;
            }

            // Found an empty position
            if(table[newIndex] == EMPTY)
            {
                if(firstDeleted != -1)
                    table[firstDeleted] = key;
                else
                    table[newIndex] = key;

                return;
            }
        }

        // Check if a deleted position was available
        if(firstDeleted != -1)
        {
            table[firstDeleted] = key;
            return;
        }

        cout << "Hash Table is Full!" << endl;
    }

    // SEARCH FUNCTION
    int search(int key)
    {
        int index = key % size;

        for(int i = 0; i < size; i++)
        {
            int newIndex = (index + i) % size;

            // Empty means key cannot exist further
            if(table[newIndex] == EMPTY)
                return -1;

            // Key found
            if(table[newIndex] == key)
                return newIndex;
        }

        return -1;
    }

    // DELETE FUNCTION
    void deleteKey(int key)
    {
        int index = search(key);

        if(index == -1)
        {
            cout << "Key not found!" << endl;
            return;
        }

        table[index] = DELETED;

        cout << "Key deleted successfully!" << endl;
    }

    // DISPLAY FUNCTION
    void display()
    {
        for(int i = 0; i < size; i++)
        {
            cout << i << " : ";

            if(table[i] == EMPTY)
                cout << "Empty";

            else if(table[i] == DELETED)
                cout << "Deleted";

            else
                cout << table[i];

            cout << endl;
        }
    }

    // DESTRUCTOR
    ~HashTable()
    {
        delete[] table;
    }
};

int main()
{
    HashTable h(10);

    h.insert(23);
    h.insert(43);
    h.insert(13);

    cout << "\nInitial Hash Table:\n";
    h.display();

    cout << "\nSearching 43: ";
    cout << h.search(43) << endl;

    cout << "\nDeleting 43:\n";
    h.deleteKey(43);

    cout << "\nAfter Deletion:\n";
    h.display();

    cout << "\nSearching 13: ";
    cout << h.search(13) << endl;

    return 0;
}
