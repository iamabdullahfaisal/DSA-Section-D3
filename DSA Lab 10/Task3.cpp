#include <iostream>
using namespace std;

int findMax(int arr[], int size)
{
    if (size == 1)
    {
        return arr[0];
    }

    int max = findMax(arr, size - 1);

    if (arr[size - 1] > max)
    {
        return arr[size - 1];
    }
    else
    {
        return max;
    }
}

int main()
{
    int arr[] = { 10, 45, 23, 89, 12 };
    int size = 5;

    int maximum = findMax(arr, size);

    cout << "Maximum element in array = " << maximum << endl;

    return 0;
}