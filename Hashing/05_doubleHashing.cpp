#include <iostream>
using namespace std;


class HashTable{
private:
    int size;
    int *table;
    const int EMPTY = -1;
    const int DELETED = -2;

    int h1(int key){
        return key%size;
    }



    int h2(int key){
        return 7 - (key%7);
    }

    int index(int key, int i){
        int ind = h1(key);
        int step = h2(key);

        return (ind+i * step) % size;
    }


    public:

    HashTable(int s){
        size = s;
        table = new int[size];

        for(int i=0;i< size;i++){
            table[i] = EMPTY;
        }

    }

    void insert(int key){
        int firstInd = -1;
        for(int i =0;i< size;i++){
            int ind = index(key,i);
            if(table[ind]==DELETED && firstInd == -1){
                firstInd = ind;
                continue;
            }

            if(table[ind]==key){
                cout << "Duplicate Exists\n";
                return;
            }

            if(table[ind]== EMPTY){
                if(firstInd!=-1){
                    table[firstInd] = key;
                }else{
                    table[ind] = key;
                }
                cout << "Key Inserted\n";
                return;
            }
        }

        if(firstInd!=-1){
            table[firstInd] = key;
            cout << "Key Inserted\n";
            return;
        }

        cout << "No available position!" << endl;

    }

    int search(int key){

        for(int i =0;i< size;i++){
            int ind = index(key,i);

            if(table[ind]== key){
                return ind;
            }

            if(table[i]==-1){
                return -1;
            }

        }

        return -1;
    }


    void deleteKey(int key){
        int ind = search(key);

        if(ind==-1){
            cout << "Key Not Found\n";
            return;
        }

        table[ind] = DELETED;
        cout << "Key deleted successfully!" << endl;
    }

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

    ~HashTable()
    {
        delete[] table;
    }
};

int main(){
     HashTable h(11);

    // Insert
    h.insert(22);
    h.insert(33);
    h.insert(44);

    cout << "\nHash Table:\n";
    h.display();

    // Search
    cout << "\nSearching 44: ";

    int index = h.search(44);

    if(index != -1)
        cout << "Found at index " << index << endl;
    else
        cout << "Not Found!" << endl;

    // Delete
    cout << "\nDeleting 22:\n";
    h.deleteKey(22);

    // Display after deletion
    cout << "\nAfter Deletion:\n";
    h.display();

    // Search after deletion
    cout << "\nSearching 44 again: ";

    index = h.search(44);

    if(index != -1)
        cout << "Found at index " << index << endl;
    else
        cout << "Not Found!" << endl;
    return 0;
}