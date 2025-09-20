#include<iostream>
#include<string>
using namespace std;

class user
{
    string mobile;
    string name;
    double amount;

    public:
    user()
    {
        mobile = "";
        name = "";
        amount = 0.0;
    }
    friend class operations;
};

class operations
{
    user a[10];
    int n;
    operations(int n1)
    {
        n = n1;
    }
    void accept();
    void display();
    void linear(int key);
    void binary(int key, int low, int high);
    void binary_r(int key, int low, int high);
    void partition(int low, int high);
    void quick(int low, int high);
}

void operations :: accept()
{
    cout<<"Enter the details of the user: \n";
    for(int i=0; i<n; i++)
    {
        cout<<"Enter the Mobile Number: ";
        cin>>a[i].mobile;
        cout<<"Enter the Name: ";
        cin>>a[i].name;
        cout<<"Enter the Bill Amount";
        cin>>a[i].amount;
    }
}

void operations :: display()
{
    cout<<"Mobile Numeber\tName\t\tBill Amount\n";
    for(int i=0; i<n; i++)
    {
        cout<<a[i].mobile<<"\t"<<a[i].name<<"\t"<<a[i].amount<<endl;
    }
}

void operations :: linear(int key)
{
    for(int i=0; i<n; i++)
    {
        
    }
}