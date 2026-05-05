#include<iostream>

using namespace std;

struct Node
{
    string word;
    string meaning;
    Node *left;
    Node *right;
};

class BST
{
private:
    Node *root;
public:
    BST(){
        root=NULL;
    }

    void addNode(string word,string meaning)
    {
        Node *p;
        p=new Node;
        p->left=NULL;
        p->right=NULL;
        p->word=word;
        p->meaning=meaning;

        if(root==NULL)
        {
            root=p;
        }

        else
        {
            Node *curr,*prev;
            curr=root;

            while(curr)
            {
                prev=curr;
                if(word==curr->word)
                {
                    cout<<"\nDuplicate Node!....";
                    return;
                }

                else if(word>curr->word)
                {
                    curr=curr->right;
                }
                else
                    curr=curr->left;
            }
            if(word>prev->word)
                prev->right=p;

            else
                prev->left=p;

        }
    }

    Node *delNode(Node *root,string key)
    {
        if(root==NULL)
            return 0;

        if(key<root->word)
            root->left=delNode(root->left,key);

        else if(key>root->word)
            root->right=delNode(root->right,key);

        else
        {
            if(root->right==NULL && root->left==NULL)
            {
                delete root;
                return NULL;
            }

            else if(root->left==NULL)
            {
                Node *temp=root->right;
                delete root;
                return temp;
            }

            else if(root->right==NULL)
            {
                Node *temp=root->left;
                delete root;
                return temp;
            }

            else
            {
                Node *temp=root->right;
                while(temp->left!=NULL)
                {
                    temp=temp->left;
                }

                root->word=temp->word;
                root->right=delNode(root->right,temp->word);
            }
        }
        return root;
    }

    void updateNode(string word)
    {
        if(root==NULL)
        {
            cout<<"\nTree Empty!!";
            return;
        }

        else
        {
            Node *curr;
            curr=root;

            while(curr)
            {
                if(word==curr->word)
                {
                    cout<<"\nEnter New Meaning: ";
                    cin>>curr->meaning;
                    break;
                }

                else if(word>curr->word)
                {
                    curr=curr->right;
                }
                else
                    curr=curr->left;
            }
        }
    }

    void displayAscBST(Node *t){
			if(t){
				displayAscBST(t->left);
				cout<<"["<<t->word<<"|"<<t->meaning<<"]  ";
				displayAscBST(t->right);
			}
		}

    void searchNode(string key)
    {
        int count=0;

        if(root==NULL)
        {
            cout<<"\nTree Empty.....";
            return;
        }

        else
        {
            Node *curr;
            curr=root;

            while(curr)
            {
                count++;
                if(key==curr->word)
                {
                    cout<<"\nWord Found!!";
                    cout<<"\nThe Number of Comparisons are: "<<count;
                    return;
                }
                else if(key>curr->word)
                {
                    curr=curr->right;
                }
                else
                    curr=curr->left;
            }

        }
        cout<<"\nNode Not Found...";
    }

    Node *returnRoot()
    {
        return root;
    }

};

int main()
{
BST t;
int choice=0;
string word,meaning;

while(choice!=6)
{
    cout<<"\n****************BST Operations**************";
    cout<<"\n1. Add Node";
	cout<<"\n2. Display BST";
	cout<<"\n3. Delete Node";
    cout<<"\n4. Update Node";
	cout<<"\n5. Search Node";
    cout<<"\n6. Exit";
    // cin.ignore();
    cout<<"\nWhat operation you want::";
	cin>>choice;

        switch(choice)
        {
            case 1:
                cout<<"\nEnter word::";
				cin>>word;
				cin.ignore();
				cout<<"\nEnter meaning::";
				cin>>meaning;
				t.addNode(word,meaning);
				break;   

            case 2:
                t.displayAscBST(t.returnRoot());
                break;
            
            case 3:
                cout<<"Enter Word To Delete:";
                cin>>word;
                t.delNode(t.returnRoot(),word);
                break;
                
            case 4:
                cout<<"Enter Word To Update:";
                cin>>word;
                t.updateNode(word);
                break;

            case 5:
                cout<<"Enter Word To Search:";
                cin>>word;
                t.searchNode(word);
                break;

            case 6:
                break;
        }
}


    return 0;
}