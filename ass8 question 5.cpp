#include <iostream>
#include <algorithm>
using namespace std;

void heapify(int arr[], int n, int i, bool ascending) {
    int extreme = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (ascending) {
        // Max Heap
        if (left < n && arr[left] > arr[extreme])
            extreme = left;

        if (right < n && arr[right] > arr[extreme])
            extreme = right;
    } else {
        // Min Heap
        if (left < n && arr[left] < arr[extreme])
            extreme = left;

        if (right < n && arr[right] < arr[extreme])
            extreme = right;
    }

    if (extreme != i) {
        swap(arr[i], arr[extreme]);
        heapify(arr, n, extreme, ascending);
    }
}

void heapSort(int arr[], int n, bool ascending) {
    // Build Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i, ascending);

    // Extract elements from Heap
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0, ascending);
    }
}

int main() {
    int arr[100], n, choice;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n < 1 || n > 100) {
        cout << "Invalid array size";
        return 0;
    }

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\n1. Increasing Order";
    cout << "\n2. Decreasing Order";
    cout << "\nEnter choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            heapSort(arr, n, true);
            break;

        case 2:
            heapSort(arr, n, false);
            break;

        default:
            cout << "Invalid choice";
            return 0;
    }

    cout << "Sorted array: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}
