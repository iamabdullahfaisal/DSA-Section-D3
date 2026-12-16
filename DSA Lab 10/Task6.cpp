
#include <iostream>
using namespace std;

// Doubly linked list node structure
struct Node
{
    int data;
    Node* next;
    Node* prev;
};

// Print list in forward direction
void printForward(Node* head)
{
    if (head == NULL)
    {
        cout << "NULL" << endl;
        return;
    }

    cout << head->data << " <-> ";
    printForward(head->next);
}

// Print list in reverse direction
void printReverse(Node* tail)
{
    if (tail == NULL)
    {
        cout << "NULL" << endl;
        return;
    }

    cout << tail->data << " <-> ";
    printReverse(tail->prev);
}

// Insert at beginning
Node* insertBeginning(Node* head, int value)
{
    Node* newNode = new Node();

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL)
    {
        head->prev = newNode;
    }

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
        newNode->prev = NULL;

        return newNode;
    }

    if (head->next == NULL)
    {
        Node* newNode = new Node();

        newNode->data = value;
        newNode->next = NULL;
        newNode->prev = head;

        head->next = newNode;

        return head;
    }

    insertEnd(head->next, value);

    return head;
}

// Insert at specific position
Node* insertPosition(Node* head, int value, int pos)
{
    if (pos < 1)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    if (pos == 1)
    {
        return insertBeginning(head, value);
    }

    if (head == NULL)
    {
        cout << "Invalid position!" << endl;
        return head;
    }

    if (pos == 2)
    {
        Node* newNode = new Node();

        newNode->data = value;
        newNode->prev = head;
        newNode->next = head->next;

        if (head->next != NULL)
        {
            head->next->prev = newNode;
        }

        head->next = newNode;

        return head;
    }

    insertPosition(head->next, value, pos - 1);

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

        if (temp != NULL)
        {
            temp->prev = NULL;
        }

        delete head;

        return temp;
    }

    head->next = deleteValue(head->next, value);

    if (head->next != NULL)
    {
        head->next->prev = head;
    }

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

        if (temp != NULL)
        {
            temp->prev = NULL;
        }

        delete head;

        return temp;
    }

    head->next = deletePosition(head->next, pos - 1);

    if (head->next != NULL)
    {
        head->next->prev = head;
    }

    return head;
}

// Search recursively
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

// Find last node recursively
Node* findTail(Node* head)
{
    if (head == NULL || head->next == NULL)
    {
        return head;
    }

    return findTail(head->next);
}

// Recursive palindrome helper
bool checkPalindrome(Node*& left, Node* right)
{
    // Base case
    if (right == NULL)
    {
        return true;
    }

    // Recursive call
    if (!checkPalindrome(left, right->next))
    {
        return false;
    }

    // Compare front and rear nodes
    if (left->data != right->data)
    {
        return false;
    }

    // Move front pointer forward
    left = left->next;

    return true;
}

// Check palindrome
bool isPalindrome(Node* head)
{
    Node* left = head;
    Node* right = head;

    if (head == NULL)
    {
        return true;
    }

    return checkPalindrome(left, right);
}

// Main function
int main()
{
    Node* head = NULL;

    // Insertion operations
    cout << "Insert at beginning: 10" << endl;
    head = insertBeginning(head, 10);
    printForward(head);

    cout << "\nInsert at end: 20" << endl;
    head = insertEnd(head, 20);
    printForward(head);

    cout << "\nInsert at end: 30" << endl;
    head = insertEnd(head, 30);
    printForward(head);

    cout << "\nInsert at position 2: 20" << endl;
    head = insertPosition(head, 20, 2);
    printForward(head);

    // Reverse traversal
    cout << "\nReverse List: ";
    printReverse(findTail(head));

    // Search operation
    cout << "\nSearch value 30:" << endl;

    int result = search(head, 30);

    if (result != -1)
        cout << "Value found at position: " << result << endl;
    else
        cout << "Value not found!" << endl;

    // Delete by value
    cout << "\nDelete value 20:" << endl;
    head = deleteValue(head, 20);
    printForward(head);

    // Delete by position
    cout << "\nDelete position 2:" << endl;
    head = deletePosition(head, 2);
    printForward(head);

    // Palindrome check
    cout << "\nPalindrome Checking:" << endl;

    if (isPalindrome(head))
        cout << "List is Palindrome." << endl;
    else
        cout << "List is NOT Palindrome." << endl;

    return 0;
}