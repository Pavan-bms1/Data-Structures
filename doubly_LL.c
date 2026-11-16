#include<stdio.h>
#include<stdlib.h>

typedef struct Node{

   struct Node *prev;
   int data;
   struct Node *next;
}*NODE;


NODE front=NULL;

NODE getnode()
{
    NODE newnode=(NODE)malloc(sizeof(struct Node));
    if(newnode==NULL){
        printf("memory allocation failed");
        return NULL;
    }
    return newnode;
}

void insert(int val){
   NODE newnode=getnode();
   if(newnode==NULL)
      return;
   if(front==NULL){
    front=newnode;
    front->data=val;
    front->prev=NULL;
    front->next=NULL;
    printf("Inserted\n");
    return;
   }
    NODE temp=front;
    front=newnode;
    front->data=val;
    temp->prev=front;
    front->next=temp;
    front->prev=NULL;
    printf("Inserted\n");
}

void delete(int val){
  if(front==NULL){
    printf("list is empty\n");
    return;
  }
  NODE current=front;
  while(current!=NULL && current->data!=val){
    current=current->next;
  }
  if(current==NULL){
    printf("The value is not found\n");
  }
  else if(current==front){
    front=front->next;
    front->prev=NULL;
    free(current);
    printf("Node with value %d is deleted\n",val);
    return;
  }
  else{
    current->prev->next=current->next;
    current->next->prev=current->prev;
    free(current);
    printf("Node with value %d is deleted\n",val);
    return;
  }

}


void display(){

  if(front==NULL){
    printf("empty list\n");
    return;
  }
  NODE temp=front;
  while(temp!=NULL){
    printf("%d->",temp->data);
    temp=temp->next;
  }
  printf("NULL\n");

}



int main()
{
     int choice, val;
        printf("\n 1. Insert (Front)\n 2. Delete\n 3. Display\n 4. Exit\n ");
    while (1) {

        printf("Enter choice:");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                insert(val);
                break;
            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                delete(val);
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}


