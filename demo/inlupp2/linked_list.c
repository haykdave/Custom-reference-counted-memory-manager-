#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "iterator.h"

link_t *ioopm_link_create(elem_t value, link_t *next)
{
    link_t *link = calloc(1, sizeof(link_t));
    link->value = value;
    link->next = next;
    return link;
}

void ioopm_link_destroy(link_t *link) {
    free(link);
}

ioopm_list_t *ioopm_linked_list_create(ioopm_eq_function *eq_fn)
{
    ioopm_list_t *list = calloc(1, sizeof(ioopm_list_t));
    list->size = 0;
    elem_t empty;
    list->sentinel = ioopm_link_create(empty, NULL);
    list->eq_function = eq_fn;
    return list;
}

static link_t *last_link(ioopm_list_t *list)
{
    link_t *curr = list->sentinel;
    while (curr->next)
    {
        curr = curr->next;
    }
    return curr;
}

// Gets link at index i, returns NULL if unavailable, return sentinel if negative
static link_t *get_link(ioopm_list_t *list, int i)
{
    if (list->size == 0)
        return NULL;
    link_t *curr = list->sentinel;
    while (i >= 0 && curr->next)
    {
        curr = curr->next;
        i--;
    }
    if (i >= 0)
    {
        return NULL;
    }
    return curr;
}

void ioopm_linked_list_destroy(ioopm_list_t *list)
{
    ioopm_linked_list_clear(list);
    free(list->sentinel);
    free(list);
}

void ioopm_linked_list_append(ioopm_list_t *list, elem_t value)
{
    last_link(list)->next = ioopm_link_create(value, NULL);
    list->size++;
}

void ioopm_linked_list_prepend(ioopm_list_t *list, elem_t value)
{
    link_t *sentinel = list->sentinel;
    link_t *next = sentinel->next;
    sentinel->next = ioopm_link_create(value, next);
    list->size++;
}

void ioopm_linked_list_insert(ioopm_list_t *list, int index, elem_t value)
{
    if (index <= 0 || ioopm_linked_list_is_empty(list))
    {
        ioopm_linked_list_prepend(list, value);
    }
    else
    {
        link_t *prev = get_link(list, index - 1);
        if (!prev)
        {
            ioopm_linked_list_append(list, value);
        }
        prev->next = ioopm_link_create(value, prev->next);
        list->size++;
    }
}
static elem_t remove_first(ioopm_list_t *list)
{
    link_t *sentinel = list->sentinel;
    link_t *next = sentinel->next;
    elem_t val = sentinel->value;
    free(sentinel);
    list->sentinel = next;
    return val;
}

// Assumes prev is not NULL and has a next
static elem_t remove_next(link_t *prev)
{
    link_t *curr = prev->next;
    prev->next = curr->next;
    elem_t val = curr->value;
    free(curr);
    return val;
}

bool ioopm_linked_list_remove(ioopm_list_t *list, int index, elem_t **value_storage)
{
    if (list->size > 0)
    {
        if (index <= 0)
        {
            **value_storage = remove_first(list);
            list->size--;
            return true;
        }
        link_t *prev = get_link(list, index - 1);
        if (!prev)
            return false;
        list->size--;
        **value_storage = remove_next(prev);
        return true;
    }
    return false;
}

bool ioopm_linked_list_get(ioopm_list_t *list, int index, elem_t **value_storage)
{
    link_t *link = get_link(list, index);
    if (!link)
        return false;
    **value_storage = link->value;
    return true;
}

bool ioopm_linked_list_contains(ioopm_list_t *list, elem_t element)
{
    link_t *curr = list->sentinel->next;
    while (curr)
    {
        if (list->eq_function(curr->value, element) == 0)
            return true;
        curr = curr->next;
    }
    return false;
}

size_t ioopm_linked_list_size(ioopm_list_t *list)
{
    return list->size;
}

bool ioopm_linked_list_is_empty(ioopm_list_t *list)
{
    return ioopm_linked_list_size(list) == 0;
}


//SVANSREKURSION

void clear_links(link_t *link)
{
    if (link == NULL)
        return;
    link_t *next = link->next;
    free(link);
    clear_links(next); // <-- Svansrekursion
}

void ioopm_linked_list_clear(ioopm_list_t *list)
{
    if (list->sentinel->next)
    {
        clear_links(list->sentinel->next);
        list->sentinel->next = NULL;
        list->size = 0;
    }
}







// void ioopm_linked_list_clear(ioopm_list_t *list)
// {
//     link_t *curr = list->sentinel;
//     if (curr->next)
//     {
//         curr = curr->next;
//         while (curr)
//         {
//             link_t *prev = curr;
//             curr = curr->next;
//             free(prev);
//         }
//     }
// }

bool ioopm_linked_list_all(ioopm_list_t *list, ioopm_list_predicate *prop, void *extra)
{
    link_t *curr = list->sentinel->next;
    int ignored = 0;
    while (curr)
    {
        if (!prop(ignored, curr->value, extra, list))
        {
            return false;
        }
        curr = curr->next;
    }
    return true;
}

bool ioopm_linked_list_any(ioopm_list_t *list, ioopm_list_predicate *prop, void *extra)
{
    link_t *curr = list->sentinel->next;
    int ignored = 0;
    while (curr)
    {
        if (prop(ignored, curr->value, extra, list))
        {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

void ioopm_linked_list_apply_to_all(ioopm_list_t *list, ioopm_apply_function *fun, void *extra)
{
    link_t *curr = list->sentinel->next;
    int ignored = 0;
    while (curr)
    {
        fun(ignored, &curr->value, extra);
        curr = curr->next;
    }
}