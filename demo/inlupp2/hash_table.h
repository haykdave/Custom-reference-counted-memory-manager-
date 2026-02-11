#pragma once
#include <stdbool.h>
#include "linked_list.h"
#include "common.h"

/**
 * @file hash_table.h
 * @author Ella Servin, Edvard Hökby
 * @date 7 okt 2025
 * @brief Simple hash table that maps elem_t keys to elem_t values
 *
 * Here typically goes a more extensive explanation of what the header
 * defines. Doxygens tags are words preceeded by either a backslash @\
 * or by an at symbol @@.
 *
 * @see $CANVAS_OBJECT_REFERENCE$/assignments/gb54499f3b7b264e3af3b68c756090f52
 */

typedef struct entry entry_t;
typedef struct hash_table ioopm_hash_table_t;
typedef bool ioopm_ht_predicate(elem_t key, elem_t value, void *extra, ioopm_hash_table_t *ht);
typedef void ioopm_ht_apply_function(elem_t key, elem_t *value, void *extra); 
typedef size_t ioopm_hash_function(elem_t key);

/// @brief Create a new hash table
/// @return A new empty hash table
ioopm_hash_table_t *ioopm_hash_table_create(ioopm_hash_function hash_func, ioopm_eq_function *val_eq_function,   ioopm_eq_function *key_eq_function);

/// @brief Delete a hash table and free its memory
/// @param ht a hash table to be deleted
void ioopm_hash_table_destroy(ioopm_hash_table_t *ht);

/// @brief add key => value entry in hash table ht
/// @param ht hash table operated upon
/// @param key key to insert
/// @param value value to insert
void ioopm_hash_table_insert(ioopm_hash_table_t *ht, elem_t key, elem_t value);

/// @brief lookup value for key in hash table ht
/// @param ht hash table operated upon
/// @param key key to lookup
/// @param result the value mapped to by key if it exists
/// @return boolean, true if key exist, else false
bool ioopm_hash_table_lookup(ioopm_hash_table_t *ht, elem_t key, elem_t *result);

/// @brief remove any mapping from key to a value
/// @param ht hash table operated upon
/// @param key key to remove
/// @param removed_item where the result will be put
/// @return returnes if remove wass sucessfull or not
bool ioopm_hash_table_remove(ioopm_hash_table_t *ht, elem_t key, elem_t *removed_item);

/// @brief returns the number of key => value entries in the hash table
/// @param h hash table operated upon
/// @return the number of key => value entries in the hash table
size_t ioopm_hash_table_size(ioopm_hash_table_t *ht);

/// @brief checks if the hash table is empty
/// @param h hash table operated upon
/// @return true is size == 0, else false
bool ioopm_hash_table_is_empty(ioopm_hash_table_t *ht);

/// @brief clear all the entries in a hash table
/// @param h hash table operated upon
void ioopm_hash_table_clear(ioopm_hash_table_t *ht);

/// @brief return the keys for all entries in a hash map (in no particular order, but same as ioopm_hash_table_values)
/// @param h hash table operated upon
/// @return an a linked list of keys
ioopm_list_t *ioopm_hash_table_keys(ioopm_hash_table_t *ht);

/// @brief return the values for all entries in a hash map (in no particular order, but same as ioopm_hash_table_keys)
/// @param h hash table operated uponS
/// @return an linked list of values for hash table h
ioopm_list_t *ioopm_hash_table_values(ioopm_hash_table_t *ht);

/// @brief takes a string and returnes a copy of a string
/// @param str string to copy
/// @return a string 
char *ioopm_strdup(char *str);

/// @brief check if a hash table has an entry with a given key
/// @param h hash table operated upon
/// @param key the key sought
bool ioopm_hash_table_has_key(ioopm_hash_table_t *ht, elem_t key);

/// @brief check if a hash table has an entry with a given value
/// @param h hash table operated upon
/// @param value the value sought
bool ioopm_hash_table_has_value(ioopm_hash_table_t *ht, elem_t *value);

/// @brief check if a predicate is satisfied by all entries in a hash table
/// @param h hash table operated upon
/// @param pred the predicate
/// @param arg extra argument to pred
bool ioopm_hash_table_all(ioopm_hash_table_t *ht, ioopm_ht_predicate *pred, void *arg);

/// @brief check if a predicate is satisfied by any entry in a hash table
/// @param h hash table operated upon
/// @param pred the predicate
/// @param arg extra argument to pred
bool ioopm_hash_table_any(ioopm_hash_table_t *ht, ioopm_ht_predicate *pred, void *arg);

/// @brief apply a function to all entries in a hash table
/// @param h hash table operated upon
/// @param apply_fun the function to be applied to all elements
/// @param arg extra argument to apply_fun
void ioopm_hash_table_apply_to_all(ioopm_hash_table_t *ht, ioopm_ht_apply_function *apply_fun, void *arg);

/// @brief hash func for int keys
/// @param key 
/// @return abs hash value for key
size_t ioopm_hash_int_func(elem_t key);

/// @brief hash function for char* keys
/// @param str string to hash
/// @return abs hash value
size_t ioopm_string_hash(elem_t key);


/// @brief compares the value of two unsigned integers
/// @param value1 integer a
/// @param value2 integer b
/// @return 0 if a == b, -1 if a<b, and 1 if a>b
int ioopm_size_t_eq_func(elem_t value_a, elem_t value_b);

/// @brief compares the value of two integers
/// @param value1 integer a
/// @param value2 integer b
/// @return 0 if a == b, -1 if a<b, and 1 if a>b
int ioopm_int_eq_func(elem_t value_a, elem_t value_b);

/// @brief compares the value of two pointers
/// @param value1 pointer a
/// @param value2 pointer b
/// @return 0 if a == b, -1 if a<b, and 1 if a>b
int ioopm_ptr_eq_func(elem_t value_a, elem_t value_b);


/// @brief compares the value of two strings
/// @param string1 first string
/// @param string2 second string
/// @return 0 if equal, a negative number if string1 < string2 and a posetive number if string1>string2
int ioopm_string_eq_func(elem_t string1, elem_t string2); 