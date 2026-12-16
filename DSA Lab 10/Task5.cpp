#include <iostream>
using namespace std;

// Node structure
struct Node
{
    int data;
    Node* next;
};

// Print linked list recursively
void printList(Node* head)
{
    if (head == NULL)
    {
        cout << "NULL" << endl;
        return;
    }

    cout << head->data << " -> ";
    printList(head->next);
}

// Insert at beginning
Node* insertBeginning(Node* head, int value)
{
    Node* newNode = new Node();
    newNode->data = value;
    newNode->next = head;

    return newNode;
}

// Insert at end recursively
Node* insertEnd(Node* head, int value)
{
    if (head == NULL)
    {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = NULL;
        return newNode;
    }

    head->next = insertEnd(head->next, value);
    return head;
}

// Insert at given position
Node* insertPosition(Node* head, int value, int pos)
{
    if (pos < 1)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    if (pos == 1)
    {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = head;
        return newNode;
    }

    if (head == NULL)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    head->next = insertPosition(head->next, value, pos - 1);
    return head;
}

// Delete node by value
Node* deleteValue(Node* head, int value)
{
    if (head == NULL)
    {
        cout << "Value not found!" << endl;
        return NULL;
    }

    if (head->data == value)
    {
        Node* temp = head->next;
        delete head;
        return temp;
    }

    head->next = deleteValue(head->next, value);
    return head;
}

// Delete node at given position
Node* deletePosition(Node* head, int pos)
{
    if (head == NULL || pos < 1)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    if (pos == 1)
    {
        Node* temp = head->next;
        delete head;
        return temp;
    }

    head->next = deletePosition(head->next, pos - 1);
    return head;
}

// Search recursively (1-based index)
int search(Node* head, int value, int pos = 1)
{
    if (head == NULL)
    {
        return -1;
    }

    if (head->data == value)
    {
        return pos;
    }

    return search(head->next, value, pos + 1);
}

// Main function
int main()
{
    Node* head = NULL;

    cout << "Insert at beginning: 10" << endl;
    head = insertBeginning(head, 10);
    printList(head);

    cout << "\nInsert at end: 30" << endl;
    head = insertEnd(head, 30);
    printList(head);

    cout << "\nInsert at position 2: 20" << endl;
    head = insertPosition(head, 20, 2);
    printList(head);

    cout << "\nInsert at position 4: 40" << endl;
    head = insertPosition(head, 40, 4);
    printList(head);

    cout << "\nDelete value 20" << endl;
    head = deleteValue(head, 20);
    printList(head);

    cout << "\nDelete position 2" << endl;
    head = deletePosition(head, 2);
    printList(head);

    cout << "\nSearch value 40" << endl;
    int result = search(head, 40);

    if (result != -1)
        cout << "Value found at position: " << result << endl;
    else
        cout << "Value not found!" << endl;

    return 0;
}