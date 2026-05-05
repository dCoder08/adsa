#include<iostream>
#define BSIZE 5
using namespace std;

struct Client
{
    long int telephone;
    string name;
};

class TelephoneDirectory
{
private:
    Client LpTable[BSIZE];
    Client QpTable[BSIZE];
    Client obj;

public:
    TelephoneDirectory()
    {
        for(int i=0;i<BSIZE;i++)
        {
            LpTable[i].telephone=-1;
            QpTable[i].telephone=-1;
        }
    }

    void readData()
    {
        cout<<"\nEnter Clients Number: ";
        cin>>obj.telephone;

        cout<<"\nEnter Client's Name: ";
        cin>>obj.name;
    }

    void insertLp()
    {
        int i,hi;
        readData();

        hi=obj.telephone%BSIZE;

        if(LpTable[hi].telephone==-1)
            LpTable[hi]=obj;
        else
        {
            i=(hi+1)%BSIZE;
            while(i!=hi)
            {
                if(LpTable[i].telephone==-1)
                {
                    LpTable[i]=obj;
                    break;
                }
                i=(i+1)%BSIZE;
            }
            if(i==hi)
                cout<<"Table Full...";
        }
    }

    void displayLp()
    {
        cout<<"\nTelephone No.\tName";
        for (int i=0;i<BSIZE;i++)
            cout<<"\n"<<LpTable[i].telephone<<"\t"<<LpTable[i].name;
    }

    void searchLp(long int telenumber)
    {
        int i,hi,noc=0;
        hi=telenumber%BSIZE;

        if(LpTable[hi].telephone==telenumber)
        {   
            cout<<"\nRecord found after "<<++noc<<" comparisons!";
            return;
        }

        i=(hi+1)%BSIZE;
        while(i!=hi)
        {
            noc++;
            if(LpTable[i].telephone==telenumber)
            {
                cout<<"\nRecord found after "<<noc<<" comparisons!";
                return;
            }
            i=(i+1)%BSIZE;
        }

        cout<<"\nRecord Not Found...";
    }

    void insertQp()
    {
        int hi,newhi;
        readData();

        hi=obj.telephone%BSIZE;

        if(QpTable[hi].telephone==-1)
            QpTable[hi]=obj;
        else
        {
            int j;
            for(j=1;j<=BSIZE;j++)
            {
                newhi=(hi+j*j)%BSIZE;

                if(QpTable[newhi].telephone==-1)
                {
                    QpTable[newhi]=obj;
                    break;
                }
            }

            if(j>BSIZE)
                cout<<"Table Full...";
        }
    }

    void searchQp(long int telenumber)
    {
        int hi,newhi,noc=0;
        hi=telenumber%BSIZE;

        if(QpTable[hi].telephone==telenumber)
        {
            cout<<"\nRecord found after "<<++noc<<" comparisons!";
            return;
        }

        int j;
        for(j=1;j<=BSIZE;j++)
        {
            newhi=(hi+j*j)%BSIZE;
            noc++;

            if(QpTable[newhi].telephone==telenumber)
            {
                cout<<"\nRecord found after "<<noc<<" comparisons!";
                return;
            }
        }

        cout<<"\nRecord NOT found even after "<<noc<<" comparisons!";
    }

    void displayQp()
    {
        cout<<"\nTelephone No.\tName";
        for (int i=0;i<BSIZE;i++)
            cout<<"\n"<<QpTable[i].telephone<<"\t"<<QpTable[i].name;
    }
};

int main()
{
    TelephoneDirectory t;
    int choice=0,choice1;
    long int telephone;

    while(choice!=4)
    {
        cout<<"\n*******  HASH TABLE - LINEAR & QUADRATIC PROBING********** \n\n";
        cout<<"\n1.INSERT RECORD\n2.DISPLAY ALL RECORD\n3.SEARCH RECORD\n4.EXIT";
        cout<<"\nWhat operations:";
        cin >> choice;

        switch(choice)
        {
        case 1:
            cout<<"\n1. Linear Probing";
            cout<<"\n2. Quadratic Probing";
            cout<<"\nWhich Probing:";
            cin>>choice1;

            if(choice1==1)
                t.insertLp();
            else
                t.insertQp();
            break;

        case 2:
            cout<<"\n1. Linear Probing";
            cout<<"\n2. Quadratic Probing";
            cout<<"\nWhich Probing:";
            cin>>choice1;

            if(choice1==1)
                t.displayLp();
            else
                t.displayQp();
            break;

        case 3:
            cout<<"\nEnter Telephone Number To Search..";
            cin>>telephone;

            cout<<"\n1. Linear Probing";
            cout<<"\n2. Quadratic Probing";
            cout<<"\nWhich Probing:";
            cin>>choice1;

            if(choice1==1)
                t.searchLp(telephone);
            else
                t.searchQp(telephone);
            break;

        case 4:
            break;
        }
    }
    return 0;
}