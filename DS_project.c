#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float marks;
    struct Student* next;
};

struct Student* head = NULL;

// Function to create a new node
struct Student* createNode(int id, char name[], float marks) {
    struct Student* newNode = (struct Student*)malloc(sizeof(struct Student));
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->marks = marks;
    newNode->next = NULL;
    return newNode;
}

// Add a new student to the list
void addStudent(int id, char name[], float marks) {
    struct Student* newNode = createNode(id, name, marks);
    if (head == NULL) {
        head = newNode;
    } else {
        struct Student* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Student %s added successfully!\n", name);
}

// Delete a student by ID
void deleteStudent(int id) {
    struct Student *temp = head, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        head = temp->next;
        free(temp);
        printf("Student with ID %d deleted successfully!\n", id);
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student with ID %d not found!\n", id);
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Student with ID %d deleted successfully!\n", id);
}

// Search for a student by ID
void searchStudent(int id) {
    struct Student* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("Record Found:\n");
            printf("ID: %d\nName: %s\nMarks: %.2f\n", temp->id, temp->name, temp->marks);
            return;
        }
        temp = temp->next;
    }
    printf("Student with ID %d not found!\n", id);
}

// Display all student records
void displayStudents() {
    struct Student* temp = head;
    if (temp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    while (temp != NULL) {
        printf("ID: %d | Name: %s | Marks: %.2f\n", temp->id, temp->name, temp->marks);
        temp = temp->next;
    }
}

// Main function
int main() {
    int choice, id;
    char name[50];
    float marks;

    printf("=== Student Record Management Using Linked List ===\n");

    do {
        printf("\n1. Add Student\n2. Delete Student\n3. Search Student\n4. Display All Students\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID: ");
                scanf("%d", &id);
                getchar();
                printf("Enter Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0'; // remove newline
                printf("Enter Marks: ");
                scanf("%f", &marks);
                addStudent(id, name, marks);
                break;

            case 2:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id);
                break;

            case 3:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                searchStudent(id);
                break;

            case 4:
                displayStudents();
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}
