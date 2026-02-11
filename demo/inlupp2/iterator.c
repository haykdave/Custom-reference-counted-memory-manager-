#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked_list.h"
#include "iterator.h"


struct ioopm_list_iterator
{
    ioopm_list_t *list; 
    link_t *current; 
    link_t *previous; 
};

ioopm_list_iterator_t *ioopm_list_iterator(ioopm_list_t *list) {
    ioopm_list_iterator_t *result = malloc(sizeof(ioopm_list_iterator_t));
    result->list = list;
    result->current = list->sentinel->next; //skippar sentinel
    result->previous = NULL;
    return result;
}

bool ioopm_iterator_has_next(ioopm_list_iterator_t *iter) {
    if(iter->current == NULL) {
        return false;
    }else if(iter->current->next == NULL) {
        return false;
    }else {
        return true;
    }
}

bool ioopm_iterator_next(ioopm_list_iterator_t *iter, elem_t **value_storage) {
    if(ioopm_iterator_has_next(iter)) {
        iter->previous = iter->current;
        iter->current = iter->current->next;
        **value_storage = iter->current->value;
        return true;
    }else{
        return false;
    }
}

bool ioopm_iterator_remove(ioopm_list_iterator_t *iter, elem_t **value_storage) {
    if(iter->current == NULL) {
        return false;
    }
    link_t *to_remove = iter->current;
    elem_t value = to_remove->value;

    link_t *next_link = to_remove->next;
    link_t *previous = iter->previous;
    ioopm_link_destroy(to_remove);

    iter->current = next_link;

    if(previous == NULL) {
        **value_storage = value;
        iter->list->sentinel->next = next_link;
        iter->list->size -= 1;
        return true;
    }else{
        previous->next = next_link;
        iter->previous = previous;
        **value_storage = value;
        iter->list->size -= 1;
    return true;
    }
}

void ioopm_iterator_insert(ioopm_list_iterator_t *iter, elem_t element) {
    if(iter->current == NULL && iter->previous == NULL) {
        iter->list->sentinel->next = ioopm_link_create(element, NULL);

        iter->current = iter->list->sentinel->next;
        iter->previous = NULL;
        iter->list->size += 1;
        return;
    }else if(iter->current != NULL && iter->previous == NULL) {
        iter->list->sentinel->next = ioopm_link_create(element, iter->current);

        iter->previous = iter->list->sentinel->next;
        iter->list->size += 1;
        return;
    }else{ 
        link_t *new_element = ioopm_link_create(element, iter->current);

        iter->previous->next = new_element;
        iter->previous = new_element;
        iter->list->size += 1;
        return;
    }
}

void ioopm_iterator_reset(ioopm_list_iterator_t *iter) {
    iter->current = iter->list->sentinel->next;
    iter->previous = NULL;
}

bool ioopm_iterator_current(ioopm_list_iterator_t *iter, elem_t **value_storage) {
    if(iter->current == NULL) {
        return false;
    }else{
        **value_storage = iter->current->value;
        return true;
    }
}

void ioopm_iterator_destroy(ioopm_list_iterator_t *iter) {
    free(iter);
} 

char **ioopm_linked_list_to_str_array(ioopm_list_t *list) {
    ioopm_list_iterator_t *iter = ioopm_list_iterator(list);
    char **result = calloc(list->size, sizeof(char *));
    elem_t *value_storage = calloc(1, sizeof(elem_t));

    bool first = ioopm_iterator_current(iter, &value_storage);
    if(!first){
        return result;
    }else{
        result[0] = (*value_storage).string;
        int count = 1;
       while(ioopm_iterator_has_next(iter)) {
        ioopm_iterator_next(iter, &value_storage);
        result[count] = (*value_storage).string;
        count++;

    } 
    }
    free(value_storage);
    return result;
}