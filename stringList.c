#include <stdio.h>
#include <string.h>
#include "llist.h"

/* ll_sort expects this exact signature. */
static int cmp_cstr(const void* a, const void* b)
{
    const char* sa = (const char*)a;
    const char* sb = (const char*)b;
    return strcmp(sa, sb);
}

int main(void) {

    LIST names = ll_create();
    if (names == NULL) {
        fprintf(stderr, "Failed to create list.\n");
        return 1;
    }

    /* String literals have static lifetime, so no payload free is needed. */
    ll_add(names, "Charlie");
    ll_add(names, "Bob");
    ll_add(names, "Eve");
    ll_add(names, "Alice");
    ll_add(names, "Diana");
    ll_add(names, "Frank");

    ll_sort(names, cmp_cstr);

    /* Preferred traversal API: iterate instead of using ll_dump. */
    Iterator it = ll_begin(names);
    while (it != NULL) {
        const char* name = (const char*)ll_get(it);
        printf("Name: %s\n", name);
        it = ll_next(it);
    }

    /* Destroys nodes/container only; payload ownership stays with client. */
    ll_destroy(names);
    return 0;

}