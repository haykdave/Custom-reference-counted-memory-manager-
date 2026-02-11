#pragma once
#include "webstore.h"

/// @brief Returns the database merchtable
ioopm_hash_table_t *ioopm_get_merch_table(db_t *database);

/// @brief Creates a merch hashtable, allocates memory.
/// @return The created hash table.
ioopm_hash_table_t *ioopm_create_merch_ht();

/// @brief Frees allocated memory for the merch hashtable.
void ioopm_merch_ht_destroy(ioopm_hash_table_t *merch_ht);

/// Will not add if name, description, price or database is NULL (0) or merch already exists.
/// The key and merch name points to the same copy of the string
/// @brief addds merchandise to the database, allocates memory for the merchandise.
/// @param name Merchandise name
/// @param description Merchandise description
/// @param price Merchandise price
/// @param database The database to add the merchandise to.
/// @return true if value was added.
bool ioopm_add_merchendise(char *name, char *description, size_t price, db_t *database);

/// user is responsible for freeing the array don't free the strings in the array
/// @brief creates an array of strings with all merchandise names in alphabetical order
/// @param database The database the merchandise is in¨
/// @param seize pointer to where the size of the array will be stored
/// @return array of all merchandise name in alphabetical order
char **ioopm_merch_to_str_arr(db_t *database, size_t *size);

/// @brief removes merchandise from the database, frees allocated memory.
/// @param database The database.
/// @param name The name of the merchandise.
/// @return true if value was found and removed.
bool ioopm_remove_merchendise(db_t *database, char *name);

/// If description or name is NULL and price is 0 it will not be changed
/// @brief edits merchandise in the database.
/// @param name The name of the merchandise to edit.
/// @param new_name The new name of the merchandise.
/// @param new_description The new description of the merchandise.
/// @param new_price The new price of the merchandise.
/// @param database The database.
bool ioopm_edit_merchendise(char *name, char *new_name, char *new_description, size_t new_price, db_t *database);


/// REQUIRES a valid entry please check that your entry exist before usage
/// @brief fetches a merch from the merch ht
/// @param merch_name name of merch
/// @param db the database merch and merch ht is stored in.
/// @return a pointer to the merch struct.
merch_t *ioopm_lookup_merch_ht(char *merch_name, db_t *db);