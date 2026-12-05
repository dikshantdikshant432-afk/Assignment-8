#include <iostream>
#include <algorithm>
using namespace std;

#define SIZE 100

class PriorityQueue {
    int heap[SIZE];
    int n;

public:
    PriorityQueue() {
        n = 0;
    }

    bool isEmpty() {
        return n == 0;
    }

    bool isFull() {
        return n == SIZE;
    }

    // Insert element into Max Heap
    void enqueue(int value) {
        if (isFull()) {
            cout << "Priority Queue Overflow\n";
            return;
        }

        int i = n++;
        heap[i] = value;

        while (i > 0 && heap[(i - 1) / 2] < heap[i]) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void heapify(int i) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && heap[left] > heap[largest])
            largest = left;

        if (right < n && heap[right] > heap[largest])
            largest = right;

        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapify(largest);
        }
    }

    // Delete highest priority element
    void dequeue() {
        if (isEmpty()) {
            cout << "Priority Queue Underflow\n";
            return;
        }

        cout << "Deleted element: " << heap[0] << endl;

        heap[0] = heap[n - 1];
        n--;

        if (n > 0)
            heapify(0);
    }

    void peek() {
        if (isEmpty())
            cout << "Priority Queue is empty\n";
        else
            cout << "Highest priority element: "
                 << heap[0] << endl;
    }

    void display() {
        if (isEmpty()) {
            cout << "Priority Queue is empty\n";
            return;
        }

        cout << "Heap elements: ";

        for (int i = 0; i < n; i++)
            cout << heap[i] << " ";

        cout << endl;
    }
};

int main() {
    PriorityQueue pq;
    int choice, value;

    do {
        cout << "\n--- PRIORITY QUEUE MENU ---\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Peek\n";
        cout << "4. Display\n";
        cout << "5. isEmpty\n";
        cout << "6. isFull\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                pq.enqueue(value);
                break;

            case 2:
                pq.dequeue();
                break;

            case 3:
                pq.peek();
                break;

            case 4:
                pq.display();
                break;

            case 5:
                cout << (pq.isEmpty() ? "Queue is empty"
                                      : "Queue is not empty") << endl;
                break;

            case 6:
                cout << (pq.isFull() ? "Queue is full"
                                     : "Queue is not full") << endl;
                break;

            case 7:
                cout << "Exiting program\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 7);

    return 0;
}
