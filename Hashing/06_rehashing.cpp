#include <iostream>
using namespace std;

class HashTable{
private:

int size;
int total = 0;
int *table;
const int EMPTY = -1;
const int DELETED = -2;
double threshold = 0.7;

int h1(int key){
    return key % size;
}

int h2(int key){
    return 7 - (key%7);
}

int index(int key,int i){
    int ind = h1(key);
    int step = h2(key);

    return (ind + i * step)%size;
}

bool isPrime(int n){

    if(n < 2){
        return false;
    }

    for(int i = 2;i*i <= n ;i++){
        if(n%i==0){
            return false;
        }
    }

    return true;
}

int nextPrime(int n){
    n++;
    while(!isPrime(n)){
        n++;
    }

    return n;
}


bool insertWithoutResize(int key){
    for(int i=0;i<size;i++){
        int ind = index(key,i);

        if(table[ind]==DELETED || table[ind]==EMPTY){
            table[ind] = key;
            total++;
            return true;
        }
    }
    return false;
}

void rehash(){
    int oldSize = size;
    int *oldTable = table;

    int newSize = nextPrime(2*oldSize);
    table = new int[newSize];

    for(int i =0;i< newSize;i++){
        table[i] = EMPTY;
    }

    total = 0;

    for(int i=0;i< oldSize;i++){
        if(oldTable[i]!=DELETED && oldTable[i]!=EMPTY){
            insertWithoutResize(oldTable[i]);
        }
    }
    size = newSize;

    delete[] oldTable;
    cout << "ReHashing Completed\n";
    cout << "New Table Size: " << newSize << endl;
}
    


public:
    HashTable(int s){
        size = s;
        table = new int[size];

        for(int i=0;i< size;i++){
            table[i] = EMPTY;
        }
    }

    double loadFactor(){
        return (double)total/size;
    }

    void insert(int key){
        if(key == DELETED || key== EMPTY){
            cout << "reserved Key"<< endl;
            return;
        }

        if(search(key)!=-1){
            cout << "Key Does Not Exist\n";
            return;
        }

        if(!insertWithoutResize(key)){
            cout << "No AVailable Position\n";
            return;
        }

        cout << "Inserted\n";

        if(loadFactor()>threshold){
            cout << "Load Factor: " << loadFactor() << endl;
            cout << "Resizing HashTable....\n";
            rehash();
        }
    }


    int search(int key){
        for(int i=0;i< size;i++){
            int ind = index(key, i);

            if(table[ind]== -1){

                return -1;
            }

            if(table[ind]==key){
                return ind;
            }

        }
        return -1;
    }

    void deleteKey(int key){
        int ind = search(key);

        if(ind == -1){
            cout << "Key Does Not Exist\n";
            return;
        }

        table[ind]= DELETED;
        cout << "deleted\n";
        total--;
    }

     void display()
    {
        cout << "\nHash Table:\n";

        for(int i = 0; i < size; i++){
            cout << i << " : ";

            if(table[i] == EMPTY)
                cout << "EMPTY";

            else if(table[i] == DELETED)
                cout << "DELETED";

            else
                cout << table[i];

            cout << endl;
        }

        cout << "\nTotal Elements: " << total;
        cout << "\nTable Size: " << size;

        cout << "\nLoad Factor: " << loadFactor() << endl;
    }


  // Destructor
    ~HashTable()
    {
        delete[] table;
    }

};



int main(){
     HashTable h(11);

    h.insert(10);
    h.insert(20);
    h.insert(30);
    h.insert(40);
    h.insert(50);
    h.insert(60);
    h.insert(70);
    h.insert(80);

    h.display();




    return 0;
}