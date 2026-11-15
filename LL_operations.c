#include <stdio.h>
#include <stdlib.h>


typedef struct Node {
    int data;
    struct Node* next;
} *NODE;


NODE createNode(int data) {
    NODE newNode = (NODE)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

NODE insertEnd(NODE head, int data) {
    NODE newNode = createNode(data);
    if (head == NULL) {
        printf("Inserted\n");
        return newNode;
    }
    NODE temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("Inserted\n");
    return head;
}


void displayList(NODE head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    NODE temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}


void sortList(NODE head) {
    if (head == NULL) {
        return;
    }
    NODE i, j;
    int temp;

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data > j->data) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
}


NODE reverseList(NODE head) {
    NODE prev = NULL;
    NODE current = head;
    NODE next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}


NODE concatenateLists(NODE head1, NODE head2) {
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }
    NODE temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;
    return head1;
}


int main() {
    NODE list1 = NULL;
    NODE list2 = NULL;
    int choice, val, n, i;
    printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Insert into List 1\n");
        printf("2. Display List 1\n");
        printf("3. Sort List 1\n");
        printf("4. Reverse List 1\n");
        printf("5. Create List 2 & Concatenate with List 1\n");
        printf("6. Exit\n");

    while (1) {

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                list1 = insertEnd(list1, val);
                break;

            case 2:
                printf("List 1: ");
                displayList(list1);
                break;

            case 3:
                sortList(list1);
                printf("List 1 sorted successfully.\n");
                displayList(list1);
                break;

            case 4:
                list1 = reverseList(list1);
                printf("List 1 reversed successfully.\n");
                displayList(list1);
                break;

            case 5:
                list2 = NULL;
                printf("How many elements in List 2? ");
                scanf("%d", &n);
                for (i = 0; i < n; i++) {
                    printf("Enter element %d: ", i + 1);
                    scanf("%d", &val);
                    list2 = insertEnd(list2, val);
                }
                printf("List 2: ");
                displayList(list2);

                list1 = concatenateLists(list1, list2);
                printf("Concatenated List (List 1 + List 2): ");
                displayList(list1);
                break;

            case 6:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
