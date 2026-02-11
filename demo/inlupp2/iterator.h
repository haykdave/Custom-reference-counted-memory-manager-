#pragma once
#include <stdbool.h>

#include "common.h"


typedef struct ioopm_list_iterator ioopm_list_iterator_t;


/// @brief Create an iterator for a given list
/// @param list the list to be iterated over
/// @return an iteration positioned at the start of list
ioopm_list_iterator_t *ioopm_list_iterator(ioopm_list_t *list);


/// @brief Checks if there are more elements to iterate over
/// @param iter the iterator
/// @return true if there is at least one more element 
bool ioopm_iterator_has_next(ioopm_list_iterator_t *iter);

/// @brief Step the iterator forward one step
/// @param iter the iterator
/// @return the next element
bool ioopm_iterator_next(ioopm_list_iterator_t *iter, elem_t **value_storage);

/// @brief Remove the current element from the underlying lis t, and setting next element as current.
/// @param iter the iterator
/// @param value_storage if an element is removed, the value is stored here
/// @return true if the vale was removed, else false
bool ioopm_iterator_remove(ioopm_list_iterator_t *iter, elem_t **value_storage);

/// NOTE: INSERT IS OPTIONAL TO IMPLEMENT 
/// @brief Insert a new element into the underlying list making the current element it's next
/// @param iter the iterator
/// @param element the element to be inserted
void ioopm_iterator_insert(ioopm_list_iterator_t *iter, elem_t element);

/// @brief Reposition the iterator at the start of the underlying list
/// @param iter the iterator
void ioopm_iterator_reset(ioopm_list_iterator_t *iter);

/// @brief Return the current element from the underlying list
/// @param value_storage if current has a value, it is stored here
/// @param iter the iterator
/// @return true if an element was found, otherwise false
bool ioopm_iterator_current(ioopm_list_iterator_t *iter, elem_t**value_storage);

/// @brief Destroy the iterator and return its resources
/// @param iter the iterator
void ioopm_iterator_destroy(ioopm_list_iterator_t *iter);

/// @brief takes a linked list and returnes the values in an array
/// @param list a linked list
/// @return an array of the values
char **ioopm_linked_list_to_str_array(ioopm_list_t *list);