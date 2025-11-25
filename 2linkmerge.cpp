#include <iostream>
using namespace std;

// ================================
// Student class (Node of DLL)
// ================================
class Student {
public:
    string name;        // Name of the student
    int prn;            // PRN number (unique ID)
    string seat_no;     // Exam seat number
    float modMarks;     // Marks in Modaptitude test
    Student* next;      // Pointer to next student
    Student* prev;      // Pointer to previous student
};

// ================================
// Mark_List class to manage list
// ================================
class Mark_List {
public:
    Student* head;      // Pointer to head node of doubly linked list

    // Constructor
    Mark_List() {
        head = NULL;
    }

    // ---------------------------------
    // Create a linked list of students
    // ---------------------------------
    void create() {
        int choice;
        while (1) {
            Student* temp = new Student();
            cout << "Enter student name: ";
            cin >> temp->name;
            cout << "Enter PRN: ";
            cin >> temp->prn;
            cout << "Enter exam seat number: ";
            cin >> temp->seat_no;
            cout << "Enter marks in Modaptitude test: ";
            cin >> temp->modMarks;

            temp->next = NULL;
            temp->prev = NULL;

            if (head == NULL) {
                // First node in the list
                head = temp;
            } else {
                // Insert at the end of the list
                Student* p = head;
                while (p->next != NULL)
                    p = p->next;
                p->next = temp;
                temp->prev = p;
            }

            cout << "Do you want to continue (1/0)? ";
            cin >> choice;
            if (choice == 0)
                break;
        }
    }

    // ---------------------------------
    // Display the entire list
    // ---------------------------------
    void display() {
        Student* temp = head;
        if (temp == NULL) {
            cout << "List is empty\n";
            return;
        }
        cout << "Name\t\tPRN\t\tSeat\t\tModaptitude Marks\n";
        while (temp != NULL) {
            cout << temp->name << "\t\t"
                 << temp->prn << "\t\t"
                 << temp->seat_no << "\t\t"
                 << temp->modMarks << endl;
            temp = temp->next;
        }
    }

    // ---------------------------------
    // Count total nodes (length)
    // ---------------------------------
    int length() {
        int count = 0;
        Student* temp = head;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    // ---------------------------------
    // Sort the list based on Modaptitude marks
    // (Bubble Sort with node swapping)
    // ---------------------------------
    void Sort() {
        Student* temp;
        Student* p1;
        Student* p2;
        int i, j, swapped, len;
        len = length();
        for (i = 0; i < len; i++) {
            temp = head;
            swapped = 0;
            for (j = 0; j < len - 1 - i; j++) {
                p1 = temp;
                p2 = temp->next;
                if (p1->modMarks > p2->modMarks) {
                    temp = Swap(p1, p2);
                    swapped = 1;
                }
                temp = temp->next;
            }
            if (swapped == 0)
                break; // Already sorted
        }
    }

    // ---------------------------------
    // Swap two adjacent nodes
    // ---------------------------------
    Student* Swap(Student* ptr1, Student* ptr2) {
        Student* temp = ptr2->next;
        if (ptr1 == head) {
            // Case: swapping at head
            head = head->next;
            ptr2->next = ptr1;
            ptr2->prev = ptr1->prev;
            ptr1->next = temp;
            ptr1->prev = ptr2;
            if (temp) temp->prev = ptr1;
        } else if (ptr2->next == NULL) {
            // Case: swapping at tail
            ptr1->prev->next = ptr2;
            ptr2->next = ptr1;
            ptr2->prev = ptr1->prev;
            ptr1->next = NULL;
            ptr1->prev = ptr2;
        } else {
            // Case: swapping in middle
            ptr1->prev->next = ptr2;
            ptr2->next = ptr1;
            ptr2->prev = ptr1->prev;
            ptr1->next = temp;
            ptr1->prev = ptr2;
            if (temp) temp->prev = ptr1;
        }
        return ptr2;
    }

    // ---------------------------------
    // Merge two sorted lists into one
    // ---------------------------------
    void Merge(Mark_List L1, Mark_List L2) {
        Student* p = L1.head;
        Student* q = L2.head;
        Student* r;

        // Handle empty list cases
        if (p == NULL) {
            head = q;
            return;
        }
        if (q == NULL) {
            head = p;
            return;
        }

        // Initialize the merged list head
        if (p->modMarks < q->modMarks) {
            r = p;
            p = p->next;
        } else {
            r = q;
            q = q->next;
        }
        head = r;

        // Merge remaining nodes
        while (p != NULL && q != NULL) {
            if (p->modMarks < q->modMarks) {
                r->next = p;
                p->prev = r;
                r = p;
                p = p->next;
            } else {
                r->next = q;
                q->prev = r;
                r = q;
                q = q->next;
            }
        }

        // Attach the remaining list (if any)
        if (p == NULL) {
            r->next = q;
            if (q) q->prev = r;
        }
        if (q == NULL) {
            r->next = p;
            if (p) p->prev = r;
        }
    }
};

// ================================
// Main program
// ================================
int main() {
    cout << "=========================\n";
    cout << " SORTING & MERGING\n";
    cout << "=========================\n";

    Mark_List L1, L2, M;

    // Create first list
    cout << "\nEnter First List Data:\n";
    L1.create();
    cout << "\n--- First List Data ---\n";
    L1.display();

    // Create second list
    cout << "\nEnter Second List Data:\n";
    L2.create();
    cout << "\n--- Second List Data ---\n";
    L2.display();

    int choice;
    do {
        cout << "\n==== MENU ====\n";
        cout << "1. Sort Lists by Modaptitude Marks\n";
        cout << "2. Merge Lists\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "\nSorted First List:\n";
                L1.Sort();
                L1.display();

                cout << "\nSorted Second List:\n";
                L2.Sort();
                L2.display();
                break;

            case 2:
                cout << "\nMerged Final List:\n";
                M.Merge(L1, L2);
                M.display();
                break;

            case 3:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice, try again.\n";
        }
    } while (choice != 3);

    return 0;
}

