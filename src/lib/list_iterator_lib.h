#pragma once
#include <stdbool.h>
#include "common_lib.h"

/**
 * @file list_iterator_lib.h
 * @author Ella Servin, Emil Nordin, Hannes Höglund, Hayk Davtyan, Teodora Rackov, Tyra Ysberg
 * Originally written by Ella Servin, Hjalmar Boström and later extended and documented
 * by the project group.
 * @date 9 january 2026
 * @brief Iterator interface for linked lists.
 *
 * Provides functions to create, traverse, modify, reset, and destroy
 * iterators over ioopm_list_t linked lists.
 */



/// @brief Create an iterator for a given list
/// @param list the list to be iterated over
/// @return a new iterator positioned at the start of the list
/// @note list cannot be NULL (internal assertion)
ioopm_list_iterator_t *
ioopm_list_iterator_lib(ioopm_list_t *list);

/// @brief Checks if there are more elements to iterate over
/// @param iter the iterator
/// @return true if there is at least one more element 
/// @note iter cannot be NULL (internal assertion)
bool  
ioopm_iterator_has_next_lib(ioopm_list_iterator_t *iter);

/// @brief Step the iterator forward one step
/// @param iter the iterator
/// @param value the next value
/// @return whether next value exists or not
/// @note iter cannot be NULL (internal assertion)
bool  
ioopm_iterator_next_lib(ioopm_list_iterator_t *iter, elem_t *value);

/// @brief Remove the current element from the underlying list
/// @param iter the iterator
/// @param removed_val the removed elem_t value
/// @return bool indicating success of removal
/// @note iter cannot be NULL (internal assertion)
bool  
ioopm_iterator_remove_lib(ioopm_list_iterator_t *iter, elem_t *removed_val);

/// @brief Insert a new element into the underlying list after the current position
/// @param iter the iterator
/// @param inserted_val the value to be inserted
/// @return bool indicating success of insertion
/// @note iter cannot be NULL (internal assertion)
bool  
ioopm_iterator_insert_lib(ioopm_list_iterator_t *iter, elem_t *inserted_val);

/// @brief Reposition the iterator at the start of the underlying list
/// @param iter the iterator
/// @note iter cannot be NULL (internal assertion)
void  
ioopm_iterator_reset_lib(ioopm_list_iterator_t *iter);

/// @brief Return the current element from the underlying list
/// @param iter the iterator
/// @param value the current value
/// @return whether current value exists and is not sentinel value
/// @note iter cannot be NULL (internal assertion)
bool  ioopm_iterator_current_lib(ioopm_list_iterator_t *iter, elem_t *value);

/// @brief Destroy the iterator and return its resources
/// @param iter the iterator
/// @note iter cannot be NULL (internal assertion)
void  
ioopm_iterator_destroy_lib(ioopm_list_iterator_t *iter);