#pragma once
#include "common_lib.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @file hash_table_lib.h
 * @author Ella Servin, Emil Nordin, Hannes Höglund, Hayk Davtyan, Teodora Rackov, Tyra Ysberg
 * Originally written by Ella Servin, Hjalmar Boström and later extended and documented
 * by the project group.
 * @date 9 january 2026
 * @brief Core types and functions for linked lists and hash tables.
 *
 * Defines unions, structs, and type aliases for elements, lists, iterators,
 * and hash tables, along with basic creation, comparison, and utility functions.
 */

typedef struct hash_table ioopm_hash_table_t;

/// @brief Create a new hash table
/// @param hash_fun supplied hash function for keys, can be NULL for default int hash
/// @param compare_fun_key function for comparing keys of same type
/// @param compare_fun_value function for compareing values of same type
/// @return A new empty hash table
ioopm_hash_table_t * 
ioopm_hash_table_create_lib (ioopm_hash_function *hash_fun, ioopm_eq_function *compare_fun_key,  ioopm_eq_function *compare_fun_value);

/// @brief rehashes the hashtable to next size
/// @param ht hash table operated opon
void  
ioopm_hash_table_rehash_lib (ioopm_hash_table_t *ht);

/// @brief Delete a hash table and free its memory
/// @param ht a hash table to be deleted
void  
ioopm_hash_table_destroy_lib (ioopm_hash_table_t *ht);

/// @brief add key => value entry in hash table ht
/// @param ht hash table operated upon
/// @param key key to insert
/// @param value value to insert
void 
ioopm_hash_table_insert_lib (ioopm_hash_table_t *ht, elem_t key, elem_t value);

/// @brief lookup value for key in hash table ht
/// @param ht hash table operated upon
/// @param key key to lookup
/// @param success pointer to update success
/// @return returns looked up value if successfull
elem_t 
ioopm_hash_table_lookup_lib (ioopm_hash_table_t *ht, elem_t key, bool *success);

/// @brief remove any mapping from key to a value
/// @param ht hash table operated upon
/// @param key key to remove
/// @param success pointer to update success
/// @return returns removed value if successfull
elem_t  
ioopm_hash_table_remove_lib (ioopm_hash_table_t *ht, elem_t key, bool *success);

/// @brief returns the number of key => value entries in the hash table
/// @param ht hash table operated upon
/// @return the number of key => value entries in the hash table
size_t  
ioopm_hash_table_size_lib (const ioopm_hash_table_t *ht);

/// @brief returns the number of buckets in the hash table
/// @param h hash table operated upon
/// @return the number of buckets in the hash table
size_t  
ioopm_hash_table_no_buckets_lib (const ioopm_hash_table_t *ht);

/// @brief checks if the hash table is empty
/// @param ht hash table operated upon
/// @return true is size == 0, else false
bool 
ioopm_hash_table_is_empty_lib (const ioopm_hash_table_t *ht);

/// @brief clear all the entries in a hash table
/// @param ht hash table operated upon
void ioopm_hash_table_clear_lib (ioopm_hash_table_t *ht);

/// @brief return the keys for all entries in a hash map (in no particular order, but same as  _hash_table_values)
/// @param ht hash table operated upon
/// @return ab pointer to array of keys for hash table h (must be freed)
ioopm_list_t * 
ioopm_hash_table_keys_lib (const ioopm_hash_table_t *ht);

/// @brief return the values for all entries in a hash map (in no particular order, but same as  _hash_table_keys)
/// @param ht hash table operated upon
/// @return an pointer to array of values for hash table h (must be freed)
ioopm_list_t * 
ioopm_hash_table_values_lib (const ioopm_hash_table_t *ht);

/// @brief check if a hash table has an entry with a given key
/// @param ht hash table operated upon
/// @param key Key to look for
/// @return True if the key exists in the hash table, false otherwise
bool  
ioopm_hash_table_has_key_lib (const ioopm_hash_table_t *ht, elem_t key);

/// @brief check if a hash table has an entry with a given value
/// @param ht hash table operated upon
/// @param value the value sought
/// @param fun function that checks equality
/// @return True if the value exists in the hash table, false otherwise
bool 
ioopm_hash_table_has_value_lib (const ioopm_hash_table_t *ht, elem_t value, ioopm_eq_function *fun);

/// @brief check if a predicate is satisfied by all entries in a hash table
/// @param ht hash table operated upon
/// @param pred the predicate
/// @param arg extra argument to pred
/// @return True if all entries satisfy the predicate, false otherwise
bool  
ioopm_hash_table_all_lib (const ioopm_hash_table_t *ht, ioopm_predicate *pred, void *arg);

/// @brief check if a predicate is satisfied by any entry in a hash table
/// @param ht hash table operated upon
/// @param pred the predicate
/// @param arg extra argument to pred
/// @return True if at least one entry satisfies the predicate, false otherwise
bool 
ioopm_hash_table_any_lib (const ioopm_hash_table_t *ht, ioopm_predicate *pred, void *arg);

/// @brief apply a function to all entries in a hash table
/// @param ht hash table operated upon
/// @param apply_fun the function to be applied to all elements
/// @param arg extra argument to apply_fun
void  
ioopm_hash_table_apply_to_all_lib ( ioopm_hash_table_t *ht, ioopm_apply_function *apply_fun, void *arg);