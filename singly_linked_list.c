
#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *link;
} *NODE;

NODE getnode()
{
    NODE newnode = (NODE)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }

    return newnode;
}

NODE frontinsert(NODE front, int ele)
{
    NODE temp = getnode();

    if (temp == NULL)
        return front;

    temp->data = ele;
    temp->link = front;

    return temp;
}

NODE insertany(NODE front, int ele, int pos)
{
    if (pos < 0)
    {
        printf("Invalid position\n");
        return front;
    }

    if (pos == 0)
        return frontinsert(front, ele);

    NODE temp = getnode();

    if (temp == NULL)
        return front;

    temp->data = ele;

    NODE temp2 = front;

    for (int i = 0; i < pos - 1; i++)
    {
        if (temp2 == NULL)
        {
            printf("Invalid position\n");
            free(temp);
            return front;
        }

        temp2 = temp2->link;
    }

    if (temp2 == NULL)
    {
        printf("Invalid position\n");
        free(temp);
        return front;
    }

    temp->link = temp2->link;
    temp2->link = temp;

    return front;
}

NODE insertend(NODE front, int ele)
{
    NODE temp = getnode();

    if (temp == NULL)
        return front;

    temp->data = ele;
    temp->link = NULL;

    if (front == NULL)
        return temp;

    NODE temp2 = front;

    while (temp2->link != NULL)
    {
        temp2 = temp2->link;
    }

    temp2->link = temp;

    return front;
}

void display(NODE front)
{
    NODE temp = front;

    if (temp == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("The list elements are: ");

    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->link;
    }

    printf("NULL\n");
}

NODE firstdelete(NODE front)
{
    if (front == NULL)
    {
        printf("List is empty\n");
        return NULL;
    }

    NODE temp = front;
    front = front->link;

    free(temp);

    return front;
}

NODE specified_delete(NODE front, int pos)
{
    if (front == NULL)
    {
        printf("List is empty\n");
        return NULL;
    }

    if (pos < 0)
    {
        printf("Invalid position\n");
        return front;
    }

    if (pos == 0)
        return firstdelete(front);

    NODE temp = front;

    for (int i = 0; i < pos - 1; i++)
    {
        if (temp->link == NULL)
        {
            printf("Invalid position\n");
            return front;
        }

        temp = temp->link;
    }

    if (temp->link == NULL)
    {
        printf("Invalid position\n");
        return front;
    }

    NODE temp2 = temp->link;
    temp->link = temp2->link;

    free(temp2);

    return front;
}

NODE Enddelete(NODE front)
{
    if (front == NULL)
    {
        printf("List is empty\n");
        return NULL;
    }

    if (front->link == NULL)
    {
        free(front);
        return NULL;
    }

    NODE temp = front;

    while (temp->link->link != NULL)
    {
        temp = temp->link;
    }

    NODE temp2 = temp->link;

    temp->link = NULL;
    free(temp2);

    return front;
}

int main()
{
    NODE front = NULL;
    int choice, ele, pos;

    while (1)
    {

        printf("1. Insert at Front\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Any Position\n");
        printf("4. Delete First Node\n");
        printf("5. Delete Last Node\n");
        printf("6. Delete at Specified Position\n");
        printf("7. Display\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &ele);
                front = frontinsert(front, ele);
                break;

            case 2:
                printf("Enter element: ");
                scanf("%d", &ele);
                front = insertend(front, ele);
                break;

            case 3:
                printf("Enter element: ");
                scanf("%d", &ele);
                printf("Enter position: ");
                scanf("%d", &pos);
                front = insertany(front, ele, pos);
                break;

            case 4:
                front = firstdelete(front);
                break;

            case 5:
                front = Enddelete(front);
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                front = specified_delete(front, pos);
                break;

            case 7:
                display(front);
                break;

            case 8:
                while (front != NULL)
                {
                    NODE temp = front;
                    front = front->link;
                    free(temp);
                }

                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
