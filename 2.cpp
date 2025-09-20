#include <iostream>
#include <stack>
#include <queue>
#include <string>
using namespace std;

// Node representing each user in the graph
class Gnode {
    int id;
    string name;
    Gnode* next;

    friend class Graph; // Granting Graph access to private members
};

class Stack {
private:
    int arr[20];
    int top;

public:
    Stack() : top(-1) {}

    void push(int value) {
        if (top >= 19) {
            cout << "Stack Overflow!" << endl;
            return;
        }
        arr[++top] = value;
    }

    int pop() {
        if (top < 0) {
            cout << "Stack Underflow!" << endl;
            return -1;
        }
        return arr[top--];
    }

    bool isEmpty() {
        return top == -1;
    }
};

class Queue {
private:
    int arr[20];
    int front, rear;

public:
    Queue() : front(-1), rear(-1) {}

    void insert(int value) {
        if (rear >= 19) {
            cout << "Queue Overflow!" << endl;
            return;
        }
        if (front == -1) front = 0;
        arr[++rear] = value;
    }

    int remove() {
        if (front == -1 || front > rear) {
            cout << "Queue Underflow!" << endl;
            return -1;
        }
        return arr[front++];
    }

    bool isEmpty() {
        return front == -1 || front > rear;
    }
};

// Graph class
class Graph {
private:
    Gnode* Head[20]; // Adjacency list
    int n;           // Number of users
    int visited[20]; // Visited array for traversals

public:
    // Default constructor
    Graph() {
        for (int i = 0; i < 20; i++) {
            Head[i] = nullptr;
            visited[i] = 0;
        }
        n = 0;
    }

    // Function to create head nodes for users
    void createHeadNodes() {
        cout << "Enter the number of users: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            Head[i] = new Gnode();
            cout << "Enter name for user with ID " << i << ": ";
            cin >> Head[i]->name;
            Head[i]->id = i;
            Head[i]->next = nullptr;
        }
    }

    // Function to create the graph (friend relationships)
    void create() {
        for (int i = 0; i < n; i++) {
            Gnode* temp = Head[i];
            char ans;

            do {
                int friendId;
                cout << "Enter ID of a friend for user " << Head[i]->name << " (ID " << i << "): ";
                cin >> friendId;

                if (friendId == i) {
                    cout << "Self-loops are not allowed!" << endl;
                } else if (friendId >= n || friendId < 0) {
                    cout << "Invalid ID. Please try again!" << endl;
                } else {
                    Gnode* curr = new Gnode();
                    curr->id = friendId;
                    curr->name = Head[friendId]->name;
                    curr->next = nullptr;
                    temp->next = curr;
                    temp = temp->next;
                }

                cout << "Do you want to add another friend for user " << Head[i]->name << "? (y/n): ";
                cin >> ans;

            } while (ans == 'y' || ans == 'Y');
        }
    }

    // Function to display the graph
    void display() {
        cout << "Friends Network (Adjacency List):" << endl;
        for (int i = 0; i < n; i++) {
            cout << Head[i]->name << " (ID " << i << "): ";
            Gnode* temp = Head[i]->next;
            while (temp != nullptr) {
                cout << temp->name << " (ID " << temp->id << ") -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
    }

    // Recursive DFS
    void DFS_recursive(int v) {
        cout << Head[v]->name << " ";
        visited[v] = 1;

        Gnode* temp = Head[v]->next;
        while (temp != nullptr) {
            if (!visited[temp->id]) {
                DFS_recursive(temp->id);
            }
            temp = temp->next;
        }
    }

    void DFS_start_recursive() {
        for (int i = 0; i < n; i++) visited[i] = 0;

        int startId;
        cout << "Enter starting user ID for DFS (recursive): ";
        cin >> startId;

        cout << "DFS (Recursive): ";
        DFS_recursive(startId);
        cout << endl;
    }

    // Non-recursive DFS
    void DFS_non_recursive() 
    {
        for (int i = 0; i < n; i++) 
        {
            visited[i] = 0;
        }

        int startId;
        cout << "Enter starting user ID for DFS (non-recursive): ";
        cin >> startId;

        Stack s;
        s.push(startId);
        visited[startId] = 1;

        cout << "DFS (Non-Recursive): ";
        while (!s.isEmpty()) 
        {
            int v = s.pop();
            cout << Head[v]->name << " ";

            Gnode* temp = Head[v]->next;
            while (temp != nullptr) 
            {
                if (!visited[temp->id]) 
                {
                    s.push(temp->id);
                    visited[temp->id] = 1;
                }
                temp = temp->next;
            }
        }
        cout << endl;
    }

    void BFS() 
    {
        for (int i = 0; i < n; i++) 
        {
            visited[i] = 0;
        }

        int startId;
        cout << "Enter starting user ID for BFS: ";
        cin >> startId;

        Queue q;
        q.insert(startId);
        visited[startId] = 1;

        cout << "BFS: ";
        while (!q.isEmpty()) 
        {
            int v = q.remove();
            cout << Head[v]->name << " ";

            Gnode* temp = Head[v]->next;
            while (temp != nullptr) 
            {
                if (!visited[temp->id]) 
                {
                    q.insert(temp->id);
                    visited[temp->id] = 1;
                }
                temp = temp->next;
            }
        }
        cout << endl;
    }
};

int main() 
{
    Graph g;
    int choice;

    do 
    {
        cout << "\nMenu:\n";
        cout << "1. Create a graph using adjacency list (Friend name, ID)\n";
        cout << "2. Display the graph\n";
        cout << "3. Perform recursive DFS traversal (using ID)\n";
        cout << "4. Perform non-recursive DFS traversal (using ID)\n";
        cout << "5. Perform BFS traversal (using ID)\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) 
        {
            case 1:
                g.createHeadNodes();
                g.create();
                break;
            case 2:
                g.display();
                break;
            case 3:
                g.DFS_start_recursive();
                break;
            case 4:
                g.DFS_non_recursive();
                break;
            case 5:
                g.BFS();
                break;
            case 6:
                cout << "Exiting the program....." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again!" << endl;
        }
    }while (choice != 6);
    return 0;
}
