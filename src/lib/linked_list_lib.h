#pragma once
#include "common_lib.h"
#include <stdbool.h>

/**
 * @file linked_list_lib.h
 * @author Ella Servin, Emil Nordin, Hannes Höglund, Hayk Davtyan, Teodora Rackov, Tyra Ysberg
 * Originally written by Ella Servin, Hjalmar Boström and later extended and documented
 * by the project group.
 * @date 9 january 2026
 * @brief Core linked list implementation and utilities.
 *
 * Provides functions to create, modify, traverse, and destroy linked lists.
 * Includes support for iterators, predicate-based queries, and applying
 * functions to all elements in a list.
 */

typedef struct list ioopm_list_t; 

typedef struct iterator ioopm_list_iterator_t;

/// @brief Creates a new empty list
/// @param eq_fn Function used to compare elements for equality in the list
/// @return an empty linked list
 ioopm_list_t * 
 ioopm_linked_list_create_lib(ioopm_eq_function *eq_fn);

/// @brief Tear down the linked list and return all its memory (but not the memory of the elements)
/// @param list the list to be destroyed
/// @note If list NULL, return (do nothing)
void  
ioopm_linked_list_destroy_lib(ioopm_list_t *list);

/// @brief Insert at the end of a linked list in O(1) time
/// @param list the linked list that will be appended
/// @param value the value to be appended
/// @note list cannot be NULL (internal assertion)
void  
ioopm_linked_list_append_lib(ioopm_list_t *list, elem_t value);

/// @brief Insert at the front of a linked list in O(1) time
/// @param list the linked list that will be prepended to
/// @param value the value to be prepended
/// @note list cannot be NULL (internal assertion)
void  
ioopm_linked_list_prepend_lib(ioopm_list_t *list, elem_t value);

/// @brief Insert an element into a linked list in O(n) time.
/// The valid values of index are [0,n] for a list of n elements,
/// where 0 means before the first element and n means after
/// the last element.
/// @param list the linked list that will be extended
/// @param index the position in the list
/// @param value the value to be inserted
/// @return if value was successfully inserted
/// @note list cannot be NULL (internal assertion)
bool  
ioopm_linked_list_insert_lib(ioopm_list_t *list, int index, elem_t value);

/// @brief Remove an element from a linked list in O(n) time.
/// The valid values of index are [0,n-1] for a list of n elements,
/// where 0 means the first element and n-1 means the last element.
/// @param list the linked list
/// @param index the position in the list
/// @param removed pointer to removed value
/// @return if value was successfully removed
/// @note list cannot be NULL (internal assertion)
bool  
ioopm_linked_list_remove_lib(ioopm_list_t *list, int index, elem_t *removed_val);

/// @brief Retrieve an element from a linked list in O(n) time.
/// The valid values of index are [0,n-1] for a list of n elements,
/// where 0 means the first element and n-1 means the last element.
/// @param list the linked list that will be extended
/// @param index the position in the list
/// @param value pointer to index value
/// @return bool depending on if index found or not
/// @note list cannot be NULL (internal assertion)
bool  
ioopm_linked_list_get_lib(ioopm_list_t *list, int index, elem_t *value);

/// @brief Test if an element is in the list
/// @param list the linked list
/// @param element the element sought
/// @return true if element is in the list, else false
/// @note list cannot be NULL (internal assertion)
bool  
ioopm_linked_list_contains_lib(ioopm_list_t *list, elem_t element);

/// @brief Lookup the number of elements in the linked list in O(1) time
/// @param list the linked list
/// @return the number of elements in the list
int  
ioopm_linked_list_size_lib(ioopm_list_t *list);

/// @brief Test whether a list is empty or not
/// @param list the linked list
/// @return true if the number of elements int the list is 0, else false
bool  
ioopm_linked_list_is_empty_lib(ioopm_list_t *list);

/// @brief Remove all elements from a linked list
/// @param list the linked list
void  
ioopm_linked_list_clear_lib(ioopm_list_t *list);

/// @brief Test if a supplied property holds for all elements in a list.
/// The function returns as soon as the return value can be determined.
/// @param list the linked list
/// @param prop the property to be tested (function pointer)
/// @param extra an additional argument (may be NULL) that will be passed to all internal calls of prop
/// @return true if prop holds for all elements in the list, else false
/// @note list, prop must not be NULL (internal assertion)
bool  
ioopm_linked_list_all_lib(ioopm_list_t *list, ioopm_predicate *prop, void *extra);

/// @brief Test if a supplied property holds for any element in a list.
/// The function returns as soon as the return value can be determined.
/// @param list the linked list
/// @param prop the property to be tested
/// @param extra an additional argument (may be NULL) that will be passed to all internal calls of prop
/// @return true if prop holds for any elements in the list, else false
/// @note list, prop must not be NULL (internal assertion)
bool  
ioopm_linked_list_any_lib(ioopm_list_t *list, ioopm_predicate *prop, void *extra);

/// @brief Apply a supplied function to all elements in a list.
/// @param list the linked list
/// @param fun the function to be applied
/// @param extra an additional argument (may be NULL) that will be passed to all internal calls of fun
/// @note list, fun must not be NULL (internal assertion)
void 
ioopm_linked_list_apply_to_all_lib(ioopm_list_t *list, ioopm_apply_function *fun, void *extra);

/// @brief Create an iterator for a given list
/// @param list the list to be iterated over
/// @return an iteration positioned at the start of list
 ioopm_list_iterator_t * _list_iterator_lib( ioopm_list_t *list);