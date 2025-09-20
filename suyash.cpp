#include <iostream>
using namespace std;

class user
{
    public:
        int mobileno;
        string name;
        int billamt;
        user()
        {
            mobileno = 0;
            name = "";
            billamt = 0;
        }

        void accept()
        {
            cout << "Enter your mobile number : ";
            cin >> mobileno;
            cout << "Enter your name : ";
            cin >> name;
            cout << "Enter bill amount : ";
            cin >> billamt;
        }

        void display()
        {
            cout << "Hello " << name << " your mobile number is : " << mobileno << endl;
            cout << "Your bill amount is : " << billamt << "\n\n";
        }
};

void linearsearch(user a[], int len)
{
    //linear search
    int elem;
    cout << "Enter the number you want to search : ";
    cin >> elem;
    for(int i=0;i<len;i++)
    {
        if(a[i].mobileno == elem)
        {
            cout << "User found : \nDetails :\n";
            a[i].display();
            break;
        }
        else if(i == len-1)
        {
            cout << "User not found\n";
        }
    }
}



int binarysearch(user a[],int len)
{
    int elem;
    cout << "Enter the mobile number you want to search : ";
    cin >> elem;

    //bubble sorting the array
    for(int i=0;i<len;i++)
    {
        for(int j=0;j<len-i-1;j++)
        {
            if(a[j].mobileno > a[j+1].mobileno)
            {
                user temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;
            }
        }
    }

    //binary searching
    int left = 0;
    int right = len;
    
    while(left<=right)
    {
        int mid = (right+left)/2;
        if(a[mid].mobileno == elem)
        {
            return(mid);
        }
        else if(elem < a[mid].mobileno)
        {
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
    }
    return(-1);
}

void heapify(user a[], int n, int i) 
{
    int largest = i;       
    int left = 2 * i + 1;   
    int right = 2 * i + 2; 

    
    if (left < n && a[left].mobileno > a[largest].mobileno)  // to see if the left child is largest and swap
    {
        largest = left;
    }

    
    if (right < n && a[right].mobileno > a[largest].mobileno) // to see if the right child is larger than the left child and swap
    {
        largest = right;
    }

    
    if (largest != i) {
        user temp = a[i];
        a[i] = a[largest];
        a[largest] = temp;

        
        heapify(a, n, largest); // call same function again recursion
    }
}

void quicksort(user a[], int low, int high) 
{
    if (low < high) 
    {
        int pivot = a[high].mobileno; // take last element as pivot
        int i = low - 1;             

        for (int j = low; j < high; j++) 
        {
            if (a[j].mobileno <= pivot) 
            {
                i++;
                user temp = a[i];
                a[i] = a[j];
                a[j] = temp; 
            }
        }

        // Place the pivot at its correct position
        user temp = a[i + 1];
        a[i + 1] = a[high];
        a[high] = temp;

        int pi = i + 1; // Partition index

        quicksort(a, low, pi - 1); 
        quicksort(a, pi + 1, high); 
    }
}


void heapsort(user a[], int n) 
{
    // to build max  heap
    for (int i = n / 2 - 1; i >= 0; i--) // this starts from root and travels its way up heapifying it
    {
        heapify(a, n, i);
    }

   //to extract elements from heap one by one
    for (int i = n - 1; i > 0; i--) 
    {
        //to move node to last , re arranging the array
        user temp = a[0];
        a[0] = a[i];
        a[i] = temp;

        heapify(a, i, 0);
    }
}

int main()
{
    int len;
    cout << "Enter the number of users : ";
    cin >> len;
    user a[len];

    for(int i=0;i<len;i++)
    {
        cout << "\nUser " << i+1 << endl;
        a[i].accept();
    }

    cout << "\n\nUser details are as follows : \n";
    for(int i=0;i<len;i++)
    {
        a[i].display();
    }
    

    cout << "\n\nEnter 1 to linear search\n";
    cout << "Enter 2 to binary search\n";
    cout << "Enter 3 to heap sort\n";
    cout << "Enter 4 to quick sort\n";
    cout << "Enter 0 to exit program\n";
    int choice = 1;
    while(choice != 0)
    {
        cout << "Enter your choice : ";
        cin >> choice;
        switch(choice)
        {
            case 0:
                choice = 0;
                break;
            case 1:
                linearsearch(a,len);
                break;
            case 2:
                int res; 
                res = binarysearch(a,len);
                if(res == -1)
                {
                    cout << "Element not found \n";
                }
                else
                {
                    cout << "Element found at index : " << res << "\n\n";
                }
                break;
            case 3:
                heapsort(a, len);
                cout << "Users sorted by mobile number:\n";
                for (int i = 0; i < len; i++) 
                {
                    a[i].display();
                }
                break;
            case 4:
                quicksort(a, 0, len - 1);
                cout << "Users sorted by mobile number using Quick Sort:\n";
                for (int i = 0; i < len; i++) 
                {
                    a[i].display();
                }
                break;

            default:
                cout << "Wrong choice\n\n";
                break;
        }
        }
    
    return(0);
}