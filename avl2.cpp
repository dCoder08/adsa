#include<iostream>
using namespace std;

struct word
{
    string key;
    string meaning;
};

struct Node
{
int height;
word data;
Node *left;
Node *right;
};

class AVL
{
private:
    Node *root;
public:
    AVL()
    {
        root=NULL;
    }

Node *getRoot()
{
    return root;
}

int height(Node *T)
{
    if(T==NULL)
        return 0;

    int lh=height(T->left);
    int rh=height(T->right);

    return max(lh,rh)+1;

}

    int difference(Node *T)
    {
        int lheight=height(T->left);
        int rheight=height(T->right);

        int bfactor=lheight-rheight;

        return bfactor;
    }

    Node *rightRotation(Node *root)
    {
        Node *child=root->left;
        Node *childRight=child->right;
        child->right=root;
        root->left=childRight;

        return child;
    }

    Node *leftRotation(Node *root)
    {
        Node *child=root->right;
        Node *childleft=child->left;
        child->left=root;
        root->right=childleft;

        return child;
    }

    Node *leftRightRotation(Node *root)
    {
      root->left=leftRotation(root->left);
      return rightRotation(root);
    }
    
          Node *rightLeftRotation(Node *root)
          {
            root->right=rightRotation(root->right);
            return leftRotation(root);
          }


    Node *balance(Node *T)
    {
        int bal_factor=difference(T);

        if(bal_factor>1)
        {
            if(difference(T->left)>=0)
                T=rightRotation(T);

            else
                T=leftRightRotation(T);
        }

        else if(bal_factor<-1)
        {
            if(difference(T->right)<=0)
                T=leftRotation(T);

            else
                T=rightLeftRotation(T);

        }

        return T;
    }


    Node *insert(Node *T, word w)
    {
        if(T==NULL)
        {
            Node *temp=new Node;
            temp->data=w;
            temp->left=temp->right=NULL;
            return temp;
    
        }

        else if(w.key<T->data.key)
        {
            T->left=insert(T->left,w);
           
        }

        else if(w.key>T->data.key)
        {
            T->right=insert(T->right,w);
           
        }
         T=balance(T);
        return T;
    }

   
    

    void insertWord(word w)
    {
        root=insert(root,w);
    }


    void display(Node *T)
    {
        if(!T)
            return;

        display(T->left);
        cout<<T->data.key<<" : "<<T->data.meaning<<"  ";
        display(T->right);
    }

};


int main()
{
AVL B;
word w;
int choice=0;

while(choice!=3)
{
    cout<<"\n********DICTIONARY STORAGE using AVL*********";
     cout<<"\n1-ADD WORD";
     cout<<"\n2-DISPLAY DICTIONARY";
     cout<<"\n3-EXIT";
     cout<<"\nEnter ur choice:";
     cin>>choice;
    cin.ignore();
    
    switch(choice)
    {
        case 1:
            cout<<"Enter Keyword: ";
            cin>>w.key;
            cin.ignore();
            cout<<"\nEnter Meaning: ";
            cin>>w.meaning;
            B.insert(B.getRoot(),w);
            break;

        case 2:
            B.display(B.getRoot());
            break;

        case 3:
            cout<<"Program Exits!";
            break;
     }
}
    return 0;
}