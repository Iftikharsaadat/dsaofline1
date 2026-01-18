#include <stdio.h>
#include <stdlib.h>

typedef struct 
{
    int *array;
    // declare variables you need
    int cap;
    int cur;
    int size;
    
} arrayList;

void init(arrayList* list)
{
    // implement initialization
    list->size=0;
    list->cap=2;
    list->cur=0;
    list->array=(int*)malloc(list->cap*sizeof(int));

}

void free_list(arrayList* list)
{
    // implement destruction of list
    list->size=0;
    list->cap=0;
    list->cur=0;
    free(list->array);
    list->array=NULL;

}

void increase_capacity(arrayList* list)
{
    // implement capacity increase
    int prev=list->cap;
    list->cap=2*list->cap;
    list->array=(int*)realloc(list->array,list->cap * sizeof(int) );
    printf("Capacity increased from %d to %d\n", prev, list->cap);
}

void decrease_capacity(arrayList* list)
{
    // implement capacity decrease
    if(list->cap<=2)return;
    int prev=list->cap;
    list->cap/=2;
    list->array=(int*)realloc(list->array,list->cap * sizeof(int) );
    printf("Capacity decreased from %d to %d\n", prev, list->cap);


}

void print(arrayList* list)
{
    // implement list printing
    if(list->size==0){
    printf("[ . ]\n");
    return;
    }
    else{
        printf("[ ");
        for(int i=0;i<list->size;i++){
            
            printf("%d ", list->array[i]);
            if(i==list->cur)
            printf("| ");
    }


    }
printf(" ]\n");


}

void insert(int item, arrayList* list)
{
     int idx;
    if (list->size == 0) {
        idx = 0;
    } else {
        idx = list->cur + 1; 
    }

    if (idx > list->size) idx = list->size;

    if (list->size  >= list->cap/2)
        increase_capacity(list);

    
    for (int i = list->size; i > idx; --i)
        list->array[i] = list->array[i - 1];

    list->array[idx] = item;
    list->size++;
    list->cur = idx; 
}

int delete_cur(arrayList* list)
{
    if (list->size == 0)
    if (list->size == 0)
        return -1;

    int item = list->array[list->cur];

    for (int i = list->cur; i < list->size - 1; i++)
        list->array[i] = list->array[i + 1];

    list->size--;

    if (list->size == 0)
        list->cur = 0;
    else if (list->cur > list->size - 1)
        list->cur = list->size - 1;

    if (list->size > 0 && list->size * 4 <= list->cap)
        decrease_capacity(list);

    return item;
}

void append(int item, arrayList* list)
{
     if (list->size >= list->cap / 2)
        increase_capacity(list);

    list->array[list->size] = item;
    list->size++;
}

int size(arrayList* list)
{
    return  list->size ;
}

void prev(int n, arrayList* list)
{
   
    if (list->size == 0){
         list->cur = 0;
          return;
         }
   
    if (n >= list->cur)
     list->cur = 0;
    else list->cur -= n;
    
}

void next(int n, arrayList* list)
{
    if (list->size == 0){
        list->cur = 0;
        return;
    }

    if (n >= list->size - 1 - list->cur)
        list->cur = list->size - 1;
    else
        list->cur += n;
}

int is_present(int n, arrayList* list)
{
    if (list->size == 0) return 0;
    for (int i = 0; i < list->size; ++i)
        if (list->array[i] == n) return 1;
    return 0;
}

void clear(arrayList* list)
{
    // implement list clearing function
    free(list->array);
    list->size = 0;
    list->cap = 2;
    list->cur = 0;
    list->array = (int*)malloc(list->cap * sizeof(int));
}


int delete_item(int item, arrayList *list)
{
    // implement item deletion function for the first occurrence
    if (list->size == 0)
        return -1;

    int index = -1;

    for (int i = 0; i < list->size; i++) {
        if (list->array[i] == item) {
            index = i;
            break;
        }
    }

    if (index == -1)
        return -1;

    for (int i = index; i < list->size - 1; i++)
        list->array[i] = list->array[i + 1];

    list->size--;

    if (list->size == 0)
        list->cur = 0;
    else if (index <= list->cur && list->cur > 0)
        list->cur--;  
    else if (list->cur >= list->size)
        list->cur = list->size - 1;

    if (list->size > 0 && list->size * 4 <= list->cap)
        decrease_capacity(list);

    return item;
  
}

void swap_ind(int ind1, int ind2, arrayList* list)
{
    // implement swap function at metioned index position 
   
   if (ind1 < 0 || ind2 < 0 || ind1 >= list->size || ind2 >= list->size)
        return;

    printf("Swap index %d and %d\n", ind1, ind2);

    int tmp = list->array[ind1];
    list->array[ind1] = list->array[ind2];
    list->array[ind2] = tmp;
}

int search(int item, arrayList* list)
{
    // implement search function
    if (list->size == 0) return -1;
    for (int i = 0; i < list->size; ++i) {
        if (list->array[i] == item) {
            list->cur = i;  
            return i;
        }
    }
    return -1;
}

int find(int ind, arrayList* list)
{
     if (ind < 0 || ind >= list->size) return -1;
    list->cur = ind;  
    return list->array[ind];
}

int update(int ind, int value, arrayList* list)
{
     // implement update function at metioned index position
    if (ind < 0 || ind >= list->size) return -1;
    int prev = list->array[ind];
    list->array[ind] = value;
    return prev;
}

int trim(arrayList* list)
{
    // implement trim function
    if (list->size == 0) return -1;
    int item = list->array[list->size - 1];
    list->size--;
    if (list->size == 0)
        list->cur = 0;
    else if (list->cur > list->size - 1)
        list->cur = list->size - 1;
    if (list->size * 4 < list->cap)
        decrease_capacity(list);
    return item;
}

void reverse(arrayList* list)
{
     // implement reverse function
   
  int i = 0, j = list->size - 1;
    while (i < j) {
        int tmp = list->array[i];
        list->array[i] = list->array[j];
        list->array[j] = tmp;
        i++; j--;
    }
   
}

// you can define helper functions you need