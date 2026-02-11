#pragma once
#include "hash_table.h"
#include "ref_count.h"


/// @brief Creates a new database
/// merch_ht: key = merch_name (string), value = merch (struct)
/// shelf_ht: key = shelf_name (string), value = shelf (struct)
/// carts_list: list of carts (struct)
/// @param rfc Reference counter for the database
/// @param db_destructor Destructor function for the database
/// @return The created database.
db_t *ioopm_database_create(ref_count_t *rfc, function1_t db_destructor);


//use realese(db)
// /// @brief Frees allocated memory for the database and merch_ht, shelf_ht and carts_list.
// void ioopm_database_destroy(db_t *db);


/// @brief Replenishes merch on an existing storage location or a new one,
/// but only one type of merch can exist on a shelf.
/// @param shelf The shelf to replenish on, could be a new one
/// @param merch The merch to replenish.
/// @param quantity How much to replenish.
/// @param db The database the merch and shelf is in.
/// @return true if the replenish was sucessfull, otherwise false.
bool ioopm_replenish(char *shelf_name, merch_t *merch, size_t quantity, db_t *db);



/// @brief Checks out a cart by calculating the price of the merch in the cart, and then
/// removing the merch in the cart from stock.
/// @param cart to check out.
/// @param db the database the cart exists in.
void ioopm_checkout(cart_t *cart, db_t *db);

/// @brief hash function for merch
size_t ioopm_merch_hash(elem_t key);
