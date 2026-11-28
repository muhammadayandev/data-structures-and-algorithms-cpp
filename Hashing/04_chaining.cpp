#include <iostream>
using namespace std;

class HashTable{
    private:
    int size;
    struct Node{
        int data;
        Node* next;


        Node(int d= 0){
            data = d;
            next = NULL;
        }
    };

    Node **table;


    int hashFunc(int key){
        return key%size;
    }

    public:

    HashTable(int s){
        size = s;
        table = new Node*[size];

        for(int i=0;i< size;i++){
            table[i] = NULL;
        }
    }

    void insert(int key){
        int index = hashFunc(key);

        Node* current = table[index];

        while(current!=NULL){
            if(current->data== key){
                cout << "\nDuplicate\n";
                return;
            }

            current = current->next;
        }

        Node * newNode = new Node(key);

        newNode->next = table[index];
        table[index] = newNode;
    }


    bool search(int key){
        int ind = hashFunc(key);

        Node* current = table[ind];

        while(current!= NULL){
            if(current->data == key){
                return true;
            }

            current = current->next;
        }

        return false;

    }


    void deleteKey(int key){
        int ind = hashFunc(key);

        Node* cur = table[ind];
        Node* prev = NULL;

        while(cur!=NULL){

            if(cur->data==key){
                if(prev==NULL){
                    table[ind] = cur->next;
                }else{
                    prev->next = cur->next;
                }

                delete cur;
                cout << "Key Deleted\n";
                return;
            }

            prev = cur;
            cur = cur->next;
        }

        cout << "Key Not Deleted\n";

    }


    void display(){
        for(int i=0;i<size;i++){
            cout << i << ": ";
            Node* cur = table[i];

            while (cur!=NULL)
            {
                cout << cur->data << " -> ";
                cur = cur->next;
            }

            cout << "NULL" << endl;

        }
    }


    ~HashTable()
    {
        for(int i = 0; i < size; i++)
        {
            Node* current = table[i];

            while(current != NULL)
            {
                Node* temp = current;

                current = current->next;

                delete temp;
            }
        }

        delete[] table;
    }







};




int main(){
  HashTable h(10);

    // Insert
    h.insert(23);
    h.insert(43);
    h.insert(13);
    h.insert(25);
    h.insert(35);

    cout << "Hash Table:\n";
    h.display();

    // Search
    cout << "\nSearching 43: ";

    if(h.search(43))
        cout << "Found!" << endl;
    else
        cout << "Not Found!" << endl;

    // Delete
    cout << "\nDeleting 43:\n";

    h.deleteKey(43);

    // Display after deletion
    cout << "\nAfter Deletion:\n";
    h.display();





    return 0;
}