#include<iostream>
#include<limits>
using namespace std;

#define MAX 50

typedef struct Node{
    struct Node *LC;
    struct Node *RC;
    string word;
    string meaning;
    
}NODE;

class Stack{
    NODE *stk[MAX];
    int top;
public:
    Stack(){ top=-1; }
    void push(NODE *val){
        if(top!=MAX-1)
            stk[++top]=val;
    }
    NODE* pop(){
        if(top!=-1)
            return stk[top--];
        return NULL;
    }
    bool isEmpty(){
        return top==-1;
    }
};

class BST{
    NODE *root;
    Stack S;
public:
    BST(){ root=NULL; }

    void setRoot(NODE* r){
        root=r;
    }

    NODE* returnroot(){
        return root;
    }

    void addNode(string word, string meaning){
        NODE *p=new NODE;
        p->LC=NULL;
        p->word=word;
        p->meaning=meaning;
        p->RC=NULL;

        if(root==NULL){
            root=p;
            return;
        }

        NODE *cur=root,*f=NULL;

        while(cur){
            f=cur;
            if(word==cur->word){
                cout<<"\nDuplicate word not allowed";
                return;
            }
            else if(word>cur->word)
                cur=cur->RC;
            else
                cur=cur->LC;
        }

        if(word>f->word)
            f->RC=p;
        else
            f->LC=p;
    }

    NODE* findMin(NODE* root){
        while(root && root->LC)
            root=root->LC;
        return root;
    }

    NODE* deleteNode(NODE* root,string key){
        if(root==NULL){
            cout<<"\nWord not found";
            return NULL;
        }

        if(key<root->word)
            root->LC=deleteNode(root->LC,key);
        else if(key>root->word)
            root->RC=deleteNode(root->RC,key);
        else{
            if(root->LC==NULL && root->RC==NULL){
                delete root;
                cout<<"\n---Word Deleted Successfully---";
                return NULL;
            }
            else if(root->LC==NULL){
                NODE* temp=root->RC;
                delete root;
                cout<<"\n---Word Deleted Successfully---";
                return temp;
            }
            else if(root->RC==NULL){
                NODE* temp=root->LC;
                delete root;
                cout<<"\n---Word Deleted Successfully---";
                return temp;
            }
            NODE* temp=findMin(root->RC);
            root->word=temp->word;
            root->meaning=temp->meaning;
            root->RC=deleteNode(root->RC,temp->word);
        }
        return root;
    }

    void updateNode(string word){
        NODE *cur=root;
        while(cur){
            if(word==cur->word){
                cin.ignore();
                cout<<"\nEnter new meaning:: ";
                getline(cin,cur->meaning);
                cout<<"\n---Meaning Updated Successfully---";
                return;
            }
            else if(word>cur->word)
                cur=cur->RC;
            else
                cur=cur->LC;
        }
        cout<<"\nWord not found";
    }

    void displayAscBST(NODE *t){
        if(t){
            displayAscBST(t->LC);
            cout<<"["<<t->word<<" | "<<t->meaning<<"]  ";
            displayAscBST(t->RC);
        }
    }

    void INORDBST(NODE *t){
        if(t){
            INORDBST(t->LC);
            S.push(t);
            INORDBST(t->RC);
        }
    }

    void displayDscBST(){
        INORDBST(root);
        while(!S.isEmpty()){
            NODE* t=S.pop();
            cout<<"["<<t->word<<" | "<<t->meaning<<"]  ";
        }
    }

    void searchNode(string key){
        NODE *cur=root;
        int count=0;

        while(cur){
            count++;
            if(key==cur->word){
                cout<<"\nWord Found";
                cout<<"\nNumber of comparisons:: "<<count;
                return;
            }
            else if(key>cur->word)
                cur=cur->RC;
            else
                cur=cur->LC;
        }
        cout<<"\nWord not found";
    }

    void deleteBST(NODE *t){
        if(t){
            deleteBST(t->LC);
            deleteBST(t->RC);
            delete t;
        }
    }
};

int main(){
    BST P;
    int choice=0;
    string word,meaning;

    while(choice!=7){
        cout<<"\n-------------BST Operations---------------";
        cout<<"\n1. Add Node";
        cout<<"\n2. Display BST";
        cout<<"\n3. Delete Node";
        cout<<"\n4. Update Node";
        cout<<"\n5. Search Node";
        cout<<"\n6. Delete Tree";
        cout<<"\n7. Exit";

        cout<<"\n\nEnter your choice:: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"\nEnter word:: ";
                cin>>word;
                cin.ignore();
                cout<<"Enter meaning:: ";
                getline(cin,meaning);
                P.addNode(word,meaning);
                break;

            case 2:
                if(P.returnroot()){
                    cout<<"\n\nWords in Ascending Order:\n";
                    P.displayAscBST(P.returnroot());
                    cout<<"\n\nWords in Descending Order:\n";
                    P.displayDscBST();
                }else{
                    cout<<"\nTree Empty!";
                }
                break;

            case 3:
                cout<<"\nEnter word to be deleted:: ";
                cin>>word;
                P.setRoot(P.deleteNode(P.returnroot(),word));
                break;

            case 4:
                cout<<"\nEnter word to update:: ";
                cin>>word;
                P.updateNode(word);
                break;

            case 5:
                cout<<"\nEnter word to search:: ";
                cin>>word;
                P.searchNode(word);
                break;

            case 6:
                P.deleteBST(P.returnroot());
                P.setRoot(NULL);
                cout<<"\n---Tree Deleted Successfully---";
                break;

            case 7:
                cout<<"\nThank You for Using Application!";
                break;

            default:
                cout<<"\nInvalid Choice!";
        }
    }
    return 0;
}