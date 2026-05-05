#include<iostream>
#include<cstring>
#include<limits>
using namespace std;

typedef struct keyword{
    char key[20];
    char meaning[100];
}WORD;

typedef struct node{
    struct node *LC;
    struct node *RC;
    WORD data;
    int height;
}NODE;

class AVL{
    NODE *root;

public:
    AVL(){ root=NULL; }

    NODE* getroot(){ return root; }

    int height(NODE *T){
        if(T==NULL) return -1;
        int lh=height(T->LC);
        int rh=height(T->RC);
        return (lh>rh?lh:rh)+1;
    }

    int difference(NODE* T){
        return height(T->LC) - height(T->RC);
    }

    NODE* rr_rotate(NODE* P){
        NODE *A=P->RC;
        P->RC=A->LC;
        A->LC=P;
        cout<<"\nRight-Right Rotation";
        return A;
    }

    NODE* ll_rotate(NODE* P){
        NODE *A=P->LC;
        P->LC=A->RC;
        A->RC=P;
        cout<<"\nLeft-Left Rotation";
        return A;
    }

    NODE* lr_rotate(NODE* P){
        P->LC=rr_rotate(P->LC);
        cout<<"\nLeft-Right Rotation";
        return ll_rotate(P);
    }

    NODE* rl_rotate(NODE* P){
        P->RC=ll_rotate(P->RC);
        cout<<"\nRight-Left Rotation";
        return rr_rotate(P);
    }

    NODE* balance(NODE* T){
        int bf=difference(T);

        if(bf>1){
            if(difference(T->LC)>0)
                T=ll_rotate(T);
            else
                T=lr_rotate(T);
        }
        else if(bf<-1){
            if(difference(T->RC)>0)
                T=rl_rotate(T);
            else
                T=rr_rotate(T);
        }
        return T;
    }

    NODE* insert(NODE* T, WORD w){
        if(T==NULL){
            T=new NODE;
            T->data=w;
            T->LC=T->RC=NULL;
            root=T;
            return T;
        }

        if(strcmp(w.key,T->data.key)<0){
            T->LC=insert(T->LC,w);
            T=balance(T);
        }
        else if(strcmp(w.key,T->data.key)>0){
            T->RC=insert(T->RC,w);
            T=balance(T);
        }

        root=T;
        return T;
    }

    void displayIN(NODE *T){
        if(T){
            displayIN(T->LC);
            cout<<T->data.key<<" : "<<T->data.meaning<<endl;
            displayIN(T->RC);
        }
    }

    void searchNode(char key[]){
        NODE *cur=root;
        int count=0;

        while(cur){
            count++;
            if(strcmp(key,cur->data.key)==0){
                cout<<"\nWord Found";
                cout<<"\nComparisons:: "<<count;
                return;
            }
            else if(strcmp(key,cur->data.key)>0)
                cur=cur->RC;
            else
                cur=cur->LC;
        }
        cout<<"\nWord Not Found";
    }
};

int main(){
    AVL B;
    int choice=0;
    WORD w;
    char key[20];

    while(choice!=4){
        cout<<"\n********DICTIONARY USING AVL********";
        cout<<"\n1. Add Word";
        cout<<"\n2. Display Dictionary";
        cout<<"\n3. Search Word";
        cout<<"\n4. Exit";
        cout<<"\nEnter your choice:: ";
        cin>>choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choice){
            case 1:
                cout<<"\nEnter keyword:: ";
                cin.getline(w.key,20);
                cout<<"Enter meaning:: ";
                cin.getline(w.meaning,100);
                B.insert(B.getroot(),w);
                break;

            case 2:
                cout<<"\nDictionary (Sorted)::\n";
                B.displayIN(B.getroot());
                break;

            case 3:
                cout<<"\nEnter keyword to search:: ";
                cin.getline(key,20);
                B.searchNode(key);
                break;

            case 4:
                cout<<"\nThank You!";
                break;

            default:
                cout<<"\nInvalid Choice!";
        }
    }
    return 0;
}