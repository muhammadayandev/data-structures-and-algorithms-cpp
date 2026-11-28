#include <iostream>
using namespace std;

class HashTable{
private:
    int *table;
    int size;

    const int EMPTY = -1;
    const int  DELETED = -2;

public:
    HashTable(int size){
        this->size = size;
        table = new int[size];

        for(int i=0;i< size;i++){
            table[i] = EMPTY;
        }
    }

    void insertKey(int key){
        int ind = (key) % size;

        for(int i= 0;i< size;i++){
            int newInd = (key + i * i)% size;

            if(table[newInd] == key){
                cout << "Duplicate\n";
                return;
            }
            int firstInd = -1;
            if(table[newInd]==DELETED && firstInd == -1){
                firstInd = newInd;
            }

            if(table[newInd]==-1){
                if(firstInd!=-1){
                    table[firstInd] = key;
                }else{
                    table[newInd] = key;
                }
                return;
            }
        }
    }


    int search(int key){
        int ind = key% size;
        for(int i= 0;i< size ;i++){
            int newInd = (key + i*i)% size;


            if(table[newInd] == -1){
                return -1;
            }

            if(table[newInd] == key){
                return newInd;
            }
        }

        return -1;
    }


    void deleteKey(int key){

        int ind = search(key);

        if(table[ind]== -1){
            cout << "Invalid Key";
            return;
        }

        table[ind] = DELETED;
    }


    void display(){
        for(int i = 0;i< size;i++){
            if(table[i]==-1){
                cout << "EMPTY\n";
            }else if(table[i]==-2){
                cout << "DELETED\n";
            }else{
                cout << table[i] << endl;
            }
        }
    }


    ~HashTable(){
        delete[] table;
    }

};


int main(){
       HashTable h(11);

    h.insertKey(22);
    h.insertKey(33);
    h.insertKey(44);

    cout << "\nHash Table:\n";
    h.display();

    cout << "\nSearching 44: ";
    cout << h.search(44) << endl;

    cout << "\nDeleting 33:\n";
    h.deleteKey(33);

    h.display();


    return 0;
}