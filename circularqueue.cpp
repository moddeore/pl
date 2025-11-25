#include <iostream>
using namespace std;

class CircularQueue {
    int front, rear, size;
    int *arr;

public:
    // Constructor
    CircularQueue(int n) {
        size = n;
        arr = new int[size];
        front = rear = -1;
    }

    // Enqueue (Insert element)
    void enqueue(int value) {
        if ((rear + 1) % size == front) {
            cout << "Queue Overflow! (Queue is Full)" << endl;
            return;
        }

        if (front == -1)  // first element
            front = 0;

        rear = (rear + 1) % size;
        arr[rear] = value;
        cout << value << " enqueued into circular queue." << endl;
    }

    // Dequeue (Remove element)
    void dequeue() {
        if (front == -1) {
            cout << "Queue Underflow! (Queue is Empty)" << endl;
            return;
        }

        cout << arr[front] << " dequeued from circular queue." << endl;

        if (front == rear) { // Only one element left
            front = rear = -1;
        } else {
            front = (front + 1) % size;
        }
    }

    // Display elements
    void display() {
        if (front == -1) {
            cout << "Queue is Empty!" << endl;
            return;
        }

        cout << "Circular Queue elements: ";
        int i = front;
        while (true) {
            cout << arr[i] << " ";
            if (i == rear)
                break;
            i = (i + 1) % size;
        }
        cout << endl;
    }
};

// Main function
int main() {
    CircularQueue q(5); // Queue of size 5

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.display();

    q.dequeue();
    q.dequeue();
    q.display();

    q.enqueue(50);
    q.enqueue(60);
    q.display();

    q.enqueue(70); // Will show overflow since 5 elements max
    return 0;
}
