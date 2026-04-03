#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "llist.h"

/* Internal node type; intentionally hidden from clients. */
struct node {
    void* data;
    struct node* next;
};

/* Internal list representation; clients only see LIST (opaque pointer). */
struct list {
    struct node* head;
    struct node* tail;
    int size;
};

LIST ll_create()
{
    struct list* list = malloc(sizeof(struct list));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}


void ll_add(LIST list, void* data) {
    if (list == NULL) {
        return;
    }

    struct node* new_node = malloc(sizeof(struct node));
    if (new_node == NULL) {
        return;
    }
    new_node->data = data;
    new_node->next = NULL;

    if (list->tail != NULL) {
        list->tail->next = new_node;
    } else {
        list->head = new_node;
    }
    list->tail = new_node;
    list->size++;
}

Iterator ll_begin(LIST list)
{
    if (list == NULL) {
        return NULL;
    }
    return list->head;
}
Iterator ll_next(Iterator it)
{
    if (it == NULL) {
        return NULL;
    }
    return it->next;
}
void* ll_get(Iterator it)
{
    if (it == NULL) {
        return NULL;
    }
    return it->data;
}

void ll_destroy(LIST list) {
    if (list == NULL) {
        return;
    }

    struct node* current = list->head;
    while (current != NULL) {
        struct node* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void ll_sort(LIST list, int (*cmp)(const void*, const void*))
{
    if (list == NULL || cmp == NULL || list->size < 2) return;

    /* Educational bubble sort: simple to read, O(n^2) for large lists. */
    bool swapped = true;
    while (swapped) {
        swapped = false;
        struct node* current = list->head;
        while (current != NULL && current->next != NULL) {
            if (cmp(current->data, current->next->data) > 0) {
                void* temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }
            current = current->next;
        }
    }
}

/* Legacy helper kept only as a reference now that iterators are used.
void ll_dump(LIST list) {
    struct node* current = list->head;
    while (current != NULL) {
        printf("%s\n", (char*)current->data);
        current = current->next;
    }
}
*/