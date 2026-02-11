#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>
#include "linked_list_lib.h"
#include "list_iterator_lib.h"

// Adjusts a potentially negative index into a valid positive index (if possible).
// Allows for "Python indexing", so index -1 would translate to the last position of the list.
static bool 
list_inner_adjust_index_lib (int index, size_t upper_bound, size_t *output_index)
{
    size_t adjusted_index;

    if (index < 0)
    { // If the provided index is negative...
        if ( (size_t)(-index) > upper_bound)
        {                 // Convert into pos. index and compare to upper_bound
            return false; // Ex: trying to insert at index -10 in a list of 5 elements
        }
        adjusted_index = (size_t)index + upper_bound; // Translate into positive index
    }
    else
    {
        adjusted_index = (size_t)index; // If index is positive
    }

    if (adjusted_index >= upper_bound)
    {                 // Final check: If the adjusted index is out of bounds
        return false; // Ex: Inputting index 10 in list of 5 elements
    }

    *output_index = adjusted_index; // Store valid index in output-pointer
    return true;
}

static link_t 
*ioopm_link_create_lib (elem_t element, link_t *next)
{
    link_t *link = calloc(1, sizeof(link_t));
    assert(link != NULL);

    link->element = element;
    link->next = next;

    return link;
}

// Create linked_list-object, initialized with sentinel link.
ioopm_list_t 
*ioopm_linked_list_create_lib (ioopm_eq_function *eq_fn)
{
    ioopm_list_t *result = calloc (1, sizeof(ioopm_list_t));
    if (!result)
    { // In case calloc fails...
        return NULL;
    }

    if (result)
    {
        result->first = result->last = calloc(1, sizeof(link_t)); // Sentinel link
        result->size = 0;
        result->function = eq_fn;
    }
    return result;
}

void 
ioopm_linked_list_clear_lib (ioopm_list_t *list)
{
    assert(list != NULL);

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);
    elem_t dummy;

    while (ioopm_iterator_has_next_lib(iter))
    {
        ioopm_iterator_next_lib(iter, &dummy);
        ioopm_iterator_remove_lib(iter, &dummy);
    }
    ioopm_iterator_destroy_lib(iter);
}

void 
ioopm_linked_list_destroy_lib (ioopm_list_t *list)
{
    assert(list != NULL);

    ioopm_linked_list_clear_lib(list);
    free(list->first);
    free(list);
}

/*
static link_t *list_find_previous(link_t *start_link, int index) {
    assert(start_link != NULL);

    link_t *cursor = start_link;

    for (int i = 0; i < index; ++i) {
        cursor = cursor->next;
    }
    return cursor;
}
*/

void 
ioopm_linked_list_prepend_lib (ioopm_list_t *list, elem_t element)
{
    assert(list != NULL);

    ioopm_linked_list_insert_lib(list, 0, element);
}

void 
ioopm_linked_list_append_lib (ioopm_list_t *list, elem_t element)
{
    assert(list != NULL);

    link_t *new_node = ioopm_link_create_lib(element, NULL);

    list->last->next = new_node;
    list->last = new_node;
    list->size += 1;
}

// Inserts given element in linked_list. Supports (some) negative indices.
bool 
ioopm_linked_list_insert_lib (ioopm_list_t *list, int index, elem_t element)
{
    assert(list != NULL);

    size_t valid_index;
    bool index_valid = list_inner_adjust_index_lib(index, list->size + 1, &valid_index);

    if (!index_valid)
    {
        return false;
    }

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);

    for (size_t i = 0; i < valid_index; ++i)
    {
        elem_t dummy;
        ioopm_iterator_next_lib(iter, &dummy);
    }

    bool result = ioopm_iterator_insert_lib(iter, &element);

    ioopm_iterator_destroy_lib(iter);
    return result;
}

// Remove an element at a specific index. returns false if removal failed (e.g. empty list, invalid index).
// Find the link to remove and if the provided removed_val pointer is valid (not NULL), it gets updated
// with the value stored in the removed link. If the removed_val pointer is NULL, the value is ignored.
// Adjust linking to bypass removed node which is then freed.
// If the removed link is the last one in the list, the last pointer is updated.
bool 
ioopm_linked_list_remove_lib (ioopm_list_t *list, int index, elem_t *removed_elem)
{
    if (!list || list->size == 0)
    {
        return false;
    }

    size_t valid_index;
    bool index_valid = list_inner_adjust_index_lib(index, list->size, &valid_index);
    if (!index_valid)
    {
        return false;
    }

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);

    // Move iterator to the element to remove
    for (size_t i = 0; i <= valid_index; ++i)
    {
        elem_t dummy;
        if (!ioopm_iterator_next_lib(iter, &dummy))
        {
            ioopm_iterator_destroy_lib(iter);
            return false;
        }
    }

    bool result = ioopm_iterator_remove_lib(iter, removed_elem);

    ioopm_iterator_destroy_lib(iter);
    return result;
}

bool 
ioopm_linked_list_get_lib (ioopm_list_t *list, int index, elem_t *element)
{
    assert(list != NULL);

    size_t valid_index;
    bool index_valid = list_inner_adjust_index_lib(index, list->size, &valid_index);

    if (!index_valid)
    {
        return false; // Index out of range
    }

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);

    for (size_t i = 0; i <= valid_index; ++i)
    {
        if (!ioopm_iterator_next_lib(iter, element))
        {
            ioopm_iterator_destroy_lib(iter);
            return false;
        }
    }

    ioopm_iterator_destroy_lib(iter);
    return true;
}

bool 
ioopm_linked_list_contains_lib (ioopm_list_t *list, elem_t element)
{
    assert(list != NULL);

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);
    elem_t value;

    while (ioopm_iterator_has_next_lib(iter))
    {
        ioopm_iterator_next_lib(iter, &value);
        if (list->function(value, element))
        {
            ioopm_iterator_destroy_lib(iter);
            return true;
        }
    }

    ioopm_iterator_destroy_lib(iter);
    return false;
}

int 
ioopm_linked_list_size_lib (ioopm_list_t *list)
{
    assert(list != NULL);

    return list->size;
}

bool 
ioopm_linked_list_is_empty_lib (ioopm_list_t *list)
{
    assert(list != NULL);

    return ioopm_linked_list_size_lib(list) == 0;
}

bool 
ioopm_linked_list_all_lib (ioopm_list_t *list, ioopm_predicate *prop, void *extra)
{
    assert(list != NULL);
    assert(prop != NULL);

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);
    elem_t value;
    int count = 0;

    while (ioopm_iterator_has_next_lib(iter))
    {
        ioopm_iterator_next_lib(iter, &value);
        if (!prop((elem_t){.i = count}, value, extra))
        {
            ioopm_iterator_destroy_lib(iter);
            return false;
        }
        count++;
    }
    ioopm_iterator_destroy_lib(iter);
    return true;
}

bool 
ioopm_linked_list_any_lib (ioopm_list_t *list, ioopm_predicate *prop, void *extra)
{
    assert(list != NULL);
    assert(prop != NULL);

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(list);
    elem_t value;
    int count = 0;

    while (ioopm_iterator_has_next_lib(iter))
    {
        ioopm_iterator_next_lib(iter, &value);
        if (prop((elem_t){.i = count}, value, extra))
        {
            ioopm_iterator_destroy_lib(iter);
            return true;
        }
        count++;
    }
    ioopm_iterator_destroy_lib(iter);
    return false;
}

void 
ioopm_linked_list_apply_to_all_lib (ioopm_list_t *list, ioopm_apply_function *fun, void *extra)
{
    assert(list != NULL);
    assert(fun != NULL);

    link_t *cursor = list->first->next; // Skip sentinel
    int count = 0;

    while (cursor != NULL)
    {
        fun((elem_t){.i = count}, &cursor->element, extra);
        cursor = cursor->next;
        count++;
    }
}