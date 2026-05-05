#include<iostream>
#include<cstring>
#include<stack>
#define MAX 20

using namespace std;

struct Node
{
    Node *left;
    char data;
    Node *right;
};



class Stack
{
Node *stk[MAX];
int top;

public:
    Stack()
    {
        top=-1;
    }

    void push(Node *val)
    {
        if(!isFull())
        {
            top++;
            stk[top]=val;
        }
    }

    Node *pop()
    {
        if(isEmpty())
        {
            cout<<"\nStack is Empty: ";
            return NULL;
        }
        else
        { 
            return stk[top--];
        }
    }

    bool isFull()
    {
        if(top==MAX-1){
            cout<<"Stack is Full.";
            return true;
        }

        else{
            return false;
        }
    }

    bool isEmpty()
    {
        if(top==-1)
            return true;

        else
            return false;
    }
};

class ExpressionTree
{
private:
    char exp[20];
    Node *root;
public:
    ExpressionTree()
    {
        root=NULL;
    }

    void readPrefixExp()
    {
        cout<<"\nEnter Prefix Emxpression: ";
        cin>>exp;
    }

    void printPrefixExp()
    {
        cout<<"\nThe Prefix Expression is: "<<exp;
    }

    bool isOperator(char token){
        return (token=='+'||token=='-'||token=='*'||token=='/');
    }

    bool isOperand(char token){
        return ((token>='a' && token<='z') || (token>='A' && token<='Z'));
    }

    void generateExpTree()
    {
        Stack s;
        Node *p;

        for(int i=strlen(exp)-1;i>=0;i--)
        {
            p=new Node;
            p->left=NULL;
            p->data=exp[i];
            p->right=NULL;
            if(isOperand(exp[i]))
                s.push(p);
            else if(isOperator(exp[i])){
                p->left=s.pop();
                p->right=s.pop();
                s.push(p);
            }
        }
        root=s.pop();
    }

    void display(Node *t)
    {
        if(t)
        {
            display(t->left);
            cout<<t->data<<" ";
            display(t->right);
        }
    }

    Node *getRoot()
    {
        return root;
    }


    void postorder()
    {

        stack<Node*>stk1,stk2;
        Node *curr;

        stk1.push(root);
        while(!stk1.empty())
        {
            curr=stk1.top();
            stk1.pop();
            stk2.push(curr);

            if(curr->left!=NULL)
                stk1.push(curr->left);

            if(curr->right!=NULL)
                stk1.push(curr->right);

        }
        while(!stk2.empty())
        {
            curr=stk2.top();
            cout<<curr->data<<" ";
            stk2.pop();
        }
    }

    
};

int main()
{
    ExpressionTree e1;
    int choice=0;

  	while(choice!=6)
  	{	
  		cout<<"\n*************Expression Tree***************";
  		cout<<"\n1. Read Expression";
  		cout<<"\n2. Print Expression";
  		cout<<"\n3. Build Tree ";
  		cout<<"\n4. Print Tree Inorder";
		cout<<"\n5. Print Tree Non Recurssive Postorder";
  		cout<<"\n6. Exit Application";
  		cout<<"\nEnter your choice::";
		cin>>choice;
  		switch (choice){
  			case 1:
				e1.readPrefixExp();
  			 	break;
  			case 2:
  			 	e1.printPrefixExp();
  			 	break;
  			case 3:
  			 	e1.generateExpTree();
  			 	break;
  			case 4:
  			 	e1.display(e1.getRoot());
  			 	break;
			case 5:
  			 
  			 	break;
  			case 6:
				cout<<"\nThanks for using Application!";
  			 	break;
  			default :
  			    cout<<"\nWrong choice!!";
  		}
  	}


    return 0;
}