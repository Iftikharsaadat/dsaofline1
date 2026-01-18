#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int element;
  struct  node* next;
  struct  node* prev;
} node;

typedef struct 
{
    // declare head, tail, cur and other variables you need

node* head;
node* tail;
node* cur;

int curr;



} linkedList;

void init(linkedList* list)
{
    // implement initialization
    list->head=NULL;
    list->tail=NULL;
    list->cur=NULL;
    list->curr=0;
    
}

void free_list(linkedList* list)
{
    // implement destruction of list
       node* temp = list->head;
    while (temp != NULL) {
        node* next = temp->next;
        free(temp);
        temp = next;
    }
    list->head = list->tail = list->cur = NULL;

}

void print(linkedList* list) {

    // implement list printing

    if(list->head==NULL){

        printf("[.]\n");

    }
    else{

node* temp=list->head;

printf("[ ");
while (temp != NULL)
{
    printf("%d ", temp->element);
    if (temp == list->cur)
    printf("| ");
    temp = temp->next;
}

    

        printf(" ]\n");
    }

}


void insert(int item, linkedList* list)
{
    // implement insert function
     
       node* newnode = (node*)malloc(sizeof(node));
       newnode->element = item;
   if(list->head==NULL){
    list->head=newnode;
    list->tail=newnode;
    list->cur=newnode;
    newnode->next = NULL;
    newnode->prev = NULL;

    list->curr=1;
    return;


   }

 newnode->next = list->cur->next;
    newnode->prev = list->cur;

    if (list->cur->next != NULL) {
        list->cur->next->prev = newnode;
    } else {
       
        list->tail = newnode;
    }

    list->cur->next = newnode;
    list->cur = newnode;
    list->curr++;


}

int delete_cur(linkedList* list)
{
    // implement deletion of current index function
  
    if (list->cur == NULL)
        return -1;

    node* temp = list->cur;
    int value = temp->element;


    if (temp->prev == NULL)
        list->head = temp->next;
    else
        temp->prev->next = temp->next;


    if (temp->next == NULL)
        list->tail = temp->prev;
    else
        temp->next->prev = temp->prev;

    list->cur = (temp->next != NULL) ? temp->next : temp->prev;

    free(temp);
    return value;
}

void append(int item, linkedList* list)
{
    // implement append function

        node* newnode =(node*) malloc(sizeof(node));
    newnode->element = item;
    newnode->next = NULL;
    newnode->prev = NULL;

    if (list->head == NULL) {
        list->head = list->tail = list->cur = newnode;
        list->curr = 0;
        return;
    }

    list->tail->next = newnode;
    newnode->prev = list->tail;
    list->tail = newnode;


}

int size(linkedList* list)
{
    // implement size function
    int count=0;
    node* temp=list->head;
    while (temp!=NULL)
    {
        count++;
        temp=temp->next;
    }
    
    return count;

}

void prev(int n, linkedList* list)
{
    // implement prev function
    node* temp=list->cur;
    for(int i=0 ; i<n ;i++){

        if(temp==list->head)
        temp=list->head;
        else
         temp=temp->prev;

    }
    
    list->cur=temp;

}

void next(int n, linkedList* list)
{
    
        node* temp=list->cur;
    for(int i=0 ; i<n ;i++){

        if(temp==list->tail)
        temp=list->tail;
        else
         temp=temp->next;

    }
    
    list->cur=temp;


}

int is_present(int n, linkedList* list)
{
    // implement presence checking function
    node* temp=list->head;
    while(temp!=NULL){

        if(temp->element==n)
        return 1;
        else
        temp=temp->next;

    }
    return 0;

}

void clear(linkedList* list)
{
    node* temp = list->head;
    while (temp != NULL) {
        node* next = temp->next;
        free(temp);
        temp = next;
    }
    list->head = list->tail = list->cur = NULL;
}


int delete_item(int item, linkedList* list)
{
    // implement item deletion function

     node* temp = list->head;

    while (temp != NULL)
    {
        if (temp->element == item)
        {
            if (temp->prev != NULL)
                temp->prev->next = temp->next;
            else
                list->head = temp->next;

            if (temp->next != NULL)
                temp->next->prev = temp->prev;
            else
                list->tail = temp->prev;

            if (list->cur == temp)
                list->cur = temp->next ? temp->next : temp->prev;

            free(temp);
            return 1;
        }
        temp = temp->next;
    }
    return 0;


}

void swap_ind(int ind1, int ind2, linkedList* list)
{
    // implement swap function
    node* temp1=NULL;
    node* temp2=NULL;
    node* temp=list->head;
    int count = 0;
    for (int i = 0 ; i<= ind2 ; i++){

        if(i==ind1)
        temp1=temp;
        if(i==ind2)
        temp2=temp;

        temp=temp->next;

    }

    int tempo=temp1->element;
    temp1->element=temp2->element;
    temp2->element=tempo;

}


int search(int item, linkedList* list)
{
    // implement search function
      node* temp=list->head;
      int count = 0;
    while(temp!=NULL){

        if(temp->element==item)
        return count;
        else{
        temp=temp->next;
        count++;

        }

    }
    return -1;


}

int find(int ind, linkedList* list)
{
    // implement find function

        if (ind < 0)
        return -1;

    node* temp = list->head;
    int size = 0;

    while (temp != NULL)
    {
        size++;
        temp = temp->next;
    }

    if (ind >= size)
        return -1;

    temp = list->head;  

    for (int i = 0; i < ind; i++)
        temp = temp->next;

    list->cur = temp;   

    return temp->element;

}

int update(int ind, int value, linkedList* list)
{
    // implement update function at metioned index position

    if (ind < 0 || ind >= size(list))
        return -1;

    node* temp = list->head;
    for(int i = 0; i < ind; i++){
        temp = temp->next;
    }

    int old = temp->element;
    temp->element = value;
    return old;


}

int trim(linkedList* list)
{
    // implement trim function
    int tempo=list->tail->element;
    node* temp=list->tail;
    list->tail=temp->prev;
    list->tail->next=NULL;
    free(temp);

return tempo;

}
void reverse(linkedList* list)
{
    // implement reverse function

    int cur_index = 0;
node* tmp = list->head;
while (tmp && tmp != list->cur) {
    tmp = tmp->next;
    cur_index++;
}
   
    
    node* temp = NULL;
    node* current = list->head;
    
    while (current != NULL) {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
    
    tmp = list->head;
    for (int i = 0; i < cur_index; i++)
    tmp = tmp->next;
    list->cur = tmp;
}


// you can define helper functions you need

// reverse betwreen two element
void reverse_pos(int ind1, int ind2, linkedList* list){
    if (ind1 >= ind2 || ind1 < 0 || ind2 >= size(list))
        return;

    node* start = list->head;
    node* end = list->head;
    
    // Find start node
    for (int i = 0; i < ind1; i++)
        start = start->next;

    // Find end node
    for (int i = 0; i < ind2; i++)
        end = end->next;
    
    // Reverse elements between start and end
    node* current = start;
    while (current != end && current->prev != end) {
        int temp = current->element;
        current->element = end->element;
        end->element = temp;
        
        current = current->next;
        end = end->prev;
    }

    if(current->next==end){
        int temp = current->element;
        current->element = end->element;
        end->element = temp;
    }
    
}
void surprise_insert(int item, linkedList* list)
{
    // implement surprise insert function
    static int count = 0;
    if (count % 2 == 0)
        insert(item, list);
    else
        append(item, list);
    count++;
}

void combine(linkedList* list){
    if(list->cur->next==NULL || list->cur->next->next==NULL || list->cur->next->next->next==NULL)
    {
       printf("invalid\n");
        return;
    }

    int temp=list->cur->element+list->cur->next->element+list->cur->next->next->element;
    list->cur->element=temp;

    if(list->cur->next->next->next==NULL)
    {
        list->tail=list->cur;
        list->cur->next=NULL;
    }
    else
    {
        list->cur->next=list->cur->next->next->next;
        list->cur->next->next->prev=list->cur;
    }
    
   // print(list);

}