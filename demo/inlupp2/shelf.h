#pragma once
#include "webstore.h"

/// @brief creates a hash table, the key is a shelf name (a string, one uppercase letter and two numbers)
/// and with value shelf_t
/// @return a hash table
ioopm_hash_table_t * ioopm_create_shelf_ht();

/// @brief destroys the hash table, and frees the allocated memory.
/// @param shelf_ht a shelf hash table to destroy
void ioopm_destroy_shelf_ht(ioopm_hash_table_t *shelf_ht);

/// @brief Creates a new shelf with merch on it and inserts it into shelf hash table.
/// @param name Name of the shelf, consits of an uppercase letter and two numbers, EX, "A12"
/// @param quantity How much on the merch to stock on the shelf.
/// @param merch What merch to stock on the shelf.
/// @param db The database the shelf and merch exists in.
/// @return True if the shelf was created, otherwise false.
bool ioopm_new_shelf(char *name, size_t quantity, merch_t *merch, db_t *db);

/// @brief Checks if a shelf name is valid. Uppercase letter followed by two digits.
/// @param shelf The shelf name to check.
/// @return True if the shelf name is valid, otherwise false.
bool ioopm_is_shelf_name(char *shelf);

/// @brief Looks up a shelf in the shelf hash table. User needs to ensure the shelf exists before calling this function.
/// @param shelf_name The name of the shelf to look up.
/// @param db The database the shelf exists in.
/// @return The shelf.
shelf_t *ioopm_lookup_shelf_ht(char *shelf_name, db_t *db);