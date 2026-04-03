#pragma once
#include <stddef.h>

/* Opaque types: callers can hold these pointers, but cannot inspect internals. */
struct list;
struct node;

typedef struct list* LIST;
typedef struct node* Iterator;

/* Allocate and return an empty list. Returns NULL on allocation failure. */
LIST ll_create();
/* Append one payload pointer to the end of the list.
 * Ownership note: client code owns payload memory/lifetime.
 */
void ll_add(LIST list, void* data);
/* Legacy helper kept for reference only now that iterators are available.
 * void ll_dump(LIST list);
 */
/* void ll_dump(LIST list); */

/* Iterator helpers for list traversal. */
Iterator ll_begin(LIST list);
Iterator ll_next(Iterator it);
void* ll_get(Iterator it);
/* Sort payload pointers using a client-provided comparator. */
void ll_sort(LIST list, int (*cmp)(const void*, const void*));
/* Free all nodes and the list container (but NOT payloads). */
void ll_destroy(LIST list);
