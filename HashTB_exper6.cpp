#include<iostream>
#include<string>
#include<limits>
using namespace std;

#define BSIZE 5

typedef struct Client{
    long int telephonN;
    string name;
}CLIENT;

class HashTable{
private:
    CLIENT LPtable[BSIZE];
    CLIENT QPtable[BSIZE];

public:
    HashTable(){
        for(int i=0;i<BSIZE;i++){
            LPtable[i].telephonN = -1;
            QPtable[i].telephonN = -1;
        }
    }

    int hashFunc(long int key){
        return key % BSIZE;
    }

    
    void insertLP(CLIENT c){
        int index = hashFunc(c.telephonN);

        for(int i=0;i<BSIZE;i++){
            int pos = (index + i) % BSIZE;

            if(LPtable[pos].telephonN == -1){
                LPtable[pos] = c;
                return;
            }
        }
        cout<<"LP Table Full!\n";
    }

    int searchLP(long int key){
        int index = hashFunc(key);
        int comparisons = 0;

        for(int i=0;i<BSIZE;i++){
            int pos = (index + i) % BSIZE;
            comparisons++;

            if(LPtable[pos].telephonN == key){
                cout<<"Found in LP at index "<<pos<<endl;
                return comparisons;
            }
        }
        return comparisons;
    }

    void displayLP(){
        cout<<"\nLinear Probing Table:\n";
        for(int i=0;i<BSIZE;i++){
            cout<<i<<" -> ";
            if(LPtable[i].telephonN != -1)
                cout<<LPtable[i].name<<" : "<<LPtable[i].telephonN;
            else
                cout<<"Empty";
            cout<<endl;
        }
    }

   
    void insertQP(CLIENT c){
        int index = hashFunc(c.telephonN);

        for(int i=0;i<BSIZE;i++){
            int pos = (index + i*i) % BSIZE;

            if(QPtable[pos].telephonN == -1){
                QPtable[pos] = c;
                return;
            }
        }
        cout<<"QP Table Full!\n";
    }

    int searchQP(long int key){
        int index = hashFunc(key);
        int comparisons = 0;

        for(int i=0;i<BSIZE;i++){
            int pos = (index + i*i) % BSIZE;
            comparisons++;

            if(QPtable[pos].telephonN == key){
                cout<<"Found in QP at index "<<pos<<endl;
                return comparisons;
            }
        }
        return comparisons;
    }

    void displayQP(){
        cout<<"\nQuadratic Probing Table:\n";
        for(int i=0;i<BSIZE;i++){
            cout<<i<<" -> ";
            if(QPtable[i].telephonN != -1)
                cout<<QPtable[i].name<<" : "<<QPtable[i].telephonN;
            else
                cout<<"Empty";
            cout<<endl;
        }
    }
};

int main(){
    HashTable ht;
    int cho;
    CLIENT c;
    long int key;

    do{
        cout<<"\n\n*** Telephone Book ***";
        cout<<"\n1. Insert";
        cout<<"\n2. Display";
        cout<<"\n3. Search & Compare";
        cout<<"\n4. Exit";
        cout<<"\nEnter choice: ";
        cin>>cho;

        switch(cho){
            case 1:
                cout<<"Enter Name: ";
                cin>>c.name;
                cout<<"Enter Phone: ";
                cin>>c.telephonN;

                ht.insertLP(c);
                ht.insertQP(c);
                break;

            case 2:
                ht.displayLP();
                ht.displayQP();
                break;

            case 3:
                cout<<"Enter phone to search: ";
                cin>>key;

                cout<<"\nSearching in LP...\n";
                cout<<"Comparisons: "<<ht.searchLP(key)<<endl;

                cout<<"\nSearching in QP...\n";
                cout<<"Comparisons: "<<ht.searchQP(key)<<endl;
                break;

            case 4:
                cout<<"Program Exit\n";
                break;

            default:
                cout<<"Invalid choice!\n";
        }

    }while(cho != 4);

    return 0;
}