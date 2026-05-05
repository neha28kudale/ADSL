#include<iostream>
#include<limits>
#include<cstring>

#define MAX 20
using namespace std;

typedef struct Node{
    struct Node *LC;
    char data;
    struct Node *RC;
}NODE;

class Stack{
    NODE *stk[MAX];
    int top;
public:
    Stack(){ top=-1; }

    void push(NODE *val){
        if(top!=MAX-1)
            stk[++top]=val;
        else
            cout<<"\nStack Full!";
    }

    NODE* pop(){
        if(top!=-1)
            return stk[top--];
        else{
            cout<<"\nStack Empty!";
            return NULL;
        }
    }

    bool isEmpty(){
        return top==-1;
    }
};

class ExpressionTree{
    char exp[20];
    NODE* root;

public:
    ExpressionTree(){ root=NULL; }

    void readPrefixExp(){
        cout<<"\nEnter Prefix Expression:: ";
        cin>>exp;
    }

    void printPrefixExp(){
        cout<<"\nPrefix Expression:: "<<exp;
    }

    bool isOperator(char t){
        return (t=='+' || t=='-' || t=='*' || t=='/' || t=='^');
    }

    bool isOperand(char t){
        return ((t>='a' && t<='z') || (t>='A' && t<='Z'));
    }

    void generateExpTree(){
        Stack S;
        NODE *p;

        for(int i=strlen(exp)-1;i>=0;i--){
            p=new NODE;
            p->data=exp[i];
            p->LC=p->RC=NULL;

            if(isOperand(exp[i])){
                S.push(p);
            }
            else if(isOperator(exp[i])){
                p->LC=S.pop();
                p->RC=S.pop();
                S.push(p);
            }
        }
        root=S.pop();
        cout<<"\nExpression Tree Created Successfully";
    }

    void displayInorder(NODE *t){
        if(t){
            displayInorder(t->LC);
            cout<<t->data<<" ";
            displayInorder(t->RC);
        }
    }

    void nonRecPost(NODE* root){
        if(root==NULL) return;

        Stack s1,s2;
        NODE* temp;

        s1.push(root);

        while(!s1.isEmpty()){
            temp=s1.pop();
            s2.push(temp);

            if(temp->LC) s1.push(temp->LC);
            if(temp->RC) s1.push(temp->RC);
        }

        while(!s2.isEmpty()){
            cout<<s2.pop()->data<<" ";
        }
    }

    NODE* getRoot(){
        return root;
    }
};

int main(){
    ExpressionTree e;
    int choice=0;

    while(choice!=6){
        cout<<"\n\n------------Expression Tree-----------";
        cout<<"\n1. Read Prefix Expression";
        cout<<"\n2. Display Prefix Expression";
        cout<<"\n3. Build Expression Tree";
        cout<<"\n4. Inorder Traversal";
        cout<<"\n5. Non-Recursive Postorder";
        cout<<"\n6. Exit";
        cout<<"\nEnter your choice:: ";
        cin>>choice;

        switch(choice){
            case 1:
                e.readPrefixExp();
                break;

            case 2:
                e.printPrefixExp();
                break;

            case 3:
                e.generateExpTree();
                break;

            case 4:
                cout<<"\nInorder Traversal:: ";
                e.displayInorder(e.getRoot());
                break;

            case 5:
                cout<<"\nPostorder (Non-Recursive):: ";
                e.nonRecPost(e.getRoot());
                break;

            case 6:
                cout<<"\nThanks for using Application!";
                break;

            default:
                cout<<"\nInvalid Choice!";
        }
    }
    return 0;
}