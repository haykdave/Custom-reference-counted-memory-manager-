// #include "list_iterator_lib.h"
#include "common_lib.h"
#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>

static link_t 
*iterator_find_previous_lib (ioopm_list_iterator_t *iter)
{
    link_t *prev = iter->list->first;
    while (prev->next != iter->current && prev->next != NULL)
    {
        prev = prev->next;
    }
    return prev;
}

ioopm_list_iterator_t 
*ioopm_list_iterator_lib (ioopm_list_t *list)
{
    assert(list != NULL);

    ioopm_list_iterator_t *iter = calloc(1, sizeof(struct iterator));
    if (!iter)
    {
        return NULL;
    }

    iter->current = list->first;
    iter->list = list;

    return iter;
}

bool 
ioopm_iterator_has_next_lib (ioopm_list_iterator_t *iter)
{
    assert(iter != NULL);

    return iter->current->next != NULL;
}

bool 
ioopm_iterator_next_lib (ioopm_list_iterator_t *iter, elem_t *element)
{
    if (!iter || !ioopm_iterator_has_next_lib(iter))
    {
        return false;
    }

    iter->current = iter->current->next;
    *element = iter->current->element;
    return true;
}

bool 
ioopm_iterator_remove_lib (ioopm_list_iterator_t *iter, elem_t *removed_elem)
{
    assert(iter != NULL);

    if (iter->current == iter->list->first || iter->current == NULL)
    {
        return false;
    }

    link_t *prev = iterator_find_previous_lib(iter);

    link_t *to_remove = iter->current;
    *removed_elem = to_remove->element;

    if (to_remove == iter->list->last)
    {
        iter->list->last = prev;
    }

    prev->next = to_remove->next;
    iter->current = prev;

    free(to_remove);
    iter->list->size -= 1;

    return true;
}

bool 
ioopm_iterator_insert_lib (ioopm_list_iterator_t *iter, elem_t *inserted_elem)
{
    assert(iter && inserted_elem);

    link_t *new_link = calloc(1, sizeof(link_t));
    if (!new_link)
    {
        return false;
    }

    new_link->element = *inserted_elem;
    new_link->next = iter->current->next;
    iter->current->next = new_link;

    if (iter->list->last == iter->current)
    {
        iter->list->last = new_link;
    }

    iter->list->size += 1;
    iter->current = new_link;

    return true;
}

void 
ioopm_iterator_reset_lib (ioopm_list_iterator_t *iter)
{
    assert(iter != NULL);

    iter->current = iter->list->first;
}

bool 
ioopm_iterator_current_lib (ioopm_list_iterator_t *iter, elem_t *element)
{
    assert(iter != NULL);

    if (iter->current == iter->list->first)
    {
        return false;
    }

    *element = iter->current->element;
    return true;
}

void 
ioopm_iterator_destroy_lib (ioopm_list_iterator_t *iter)
{
    assert(iter != NULL);

    free(iter);
}