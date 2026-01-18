#include <stdio.h>
// #include "arrayList.h"
#include "linkedList.h"

int main()
{
    FILE* file = fopen("in.txt", "r");
    if(file == NULL){
        return 1;
    }

   // arrayList list;
     linkedList list;
    init(&list);

    int func, param, param2;
    while(fscanf(file, "%d", &func) == 1 && func != 0)
    {
        if(func == 1 && fscanf(file, "%d", &param) == 1){
            printf("Insert %d\n", param);
            insert(param, &list);
            print(&list);
        }
        else if(func == 2){
            printf("Delete current item\n");
            int ret = delete_cur(&list);
            if(ret>=0){
                print(&list);
                printf("%d is deleted\n", ret);
            }
            else
                printf("List is empty\n");
        }
        else if(func == 3 && fscanf(file, "%d", &param) == 1){
            printf("Append %d\n", param);
            append(param, &list);
            print(&list);
        }
        else if(func == 4){
            int ret = size(&list);
            printf("Size of the list is %d\n", ret);
        }
        else if(func == 5 && fscanf(file, "%d", &param) == 1){
            printf("Prev %d\n", param);
            prev(param, &list);
            print(&list);
        }
        else if(func == 6 && fscanf(file, "%d", &param) == 1){
            printf("Next %d\n", param);
            next(param, &list);
            print(&list);
        }
        else if(func == 7 && fscanf(file, "%d", &param) == 1){
            int ret = is_present(param, &list);
            if(ret){
                printf("%d is present\n", param);
            }
            else{
                printf("%d is not present\n", param);
            }
        }
        
        // implement the remaining functionality here

        else if (func == 8)
        {
            printf("Clear the list\n");
            clear(&list);
            print(&list);
        }
        else if (func == 9 && fscanf(file, "%d", &param) == 1)
        {
            printf("Delete %d\n", param);
            int ret = delete_item(param, &list);
            if (ret >= 0)
            {
                print(&list);
                printf("%d is deleted\n", ret);
            }
            else
                printf("%d is not found\n", param);
        }
        else if (func == 10 && fscanf(file, "%d %d", &param, &param2) == 2)
        {
            printf("Swap index %d and %d\n", param, param2);
            swap_ind(param, param2, &list);
            print(&list);
        }
        else if (func == 11 && fscanf(file, "%d", &param) == 1)
        {
            printf("Search %d\n", param);
            int idx = search(param, &list);
            if (idx >= 0)
            {
                print(&list);
                printf("%d is found at %d\n", param, idx);
            }
            else
            {
                printf("%d is not found\n", param);
            }
        }
        else if (func == 12 && fscanf(file, "%d", &param) == 1)
        {
            printf("Find %d\n", param);
            int idx = find(param, &list);
            if (idx >= 0)
            {
                print(&list);
                printf("%d is found at %d\n", idx, param);
            }
            else
            {
                printf("%d is not a valid index\n", param);
            }
        }
        else if (func == 13 && fscanf(file, "%d", &param) == 1)
        {
            printf("Update element at %d\n", param);
            if (fscanf(file, "%d", &param2) == 1)
            {
                int prev_element = update(param, param2, &list);
                if (prev_element >= 0)
                {
                    print(&list);
                    printf("%d is updated by %d\n", prev_element, param2);
                }
                else
                {
                    printf("%d is not a valid index\n", param);
                }
            }
        }
        else if (func == 14)
        {
            printf("Trim\n");
            int s = trim(&list);
            if (s >= 0)
            {
                print(&list);
                printf("%d removed\n", s);
            }
        }
        else if (func == 15)
        {
            printf("Reverse\n");
            reverse(&list);
            print(&list);
        }
        else if (func == 16 && fscanf(file, "%d %d", &param, &param2) == 2)
        {
            printf("Reverse between %d and %d positions\n", param, param2);
            reverse_pos(param, param2, &list);
            print(&list);
        }
        else if (func == 17 && fscanf(file, "%d", &param) == 1)
        {
            printf("surprise insert\n");
            surprise_insert(param, &list);
            print(&list);
        }
        else if (func == 18 )
        {
            printf("combine\n");
            combine( &list);
            print(&list);
        }
       
    }

    printf("\nEND");
    fclose(file);

    return 0;

 
}