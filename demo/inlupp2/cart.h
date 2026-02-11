#pragma once
#include "webstore.h"

/// @brief creates a cart strukt to store merch the user wants to buy and the quantity of merch to buy.
/// it has a cart id , a number based on how many carts have been created, and a hashtable
/// the hashtable has merch_name as key and quantity of merch to buy as value.
/// @param db The database the cart is added to
/// @return a hash table with merch_name = key and quantities = value.
cart_t *ioopm_create_cart(db_t *db);


/// @brief destroys the cart and frees anny allocated memory of cart.
/// @param cart to remove.
void ioopm_remove_cart(cart_t *cart, db_t *db);

/// Cart is stored as a hashtable with a merch struct as key
/// @brief add an item to a shopping cart
/// @param cart shopping cart
/// @param merch_name name of merch
/// @param quantity how much of merch to add to shopping cart
/// @param database The database the cart is stored in
/// @return true if merch was added, false if merch was not added
bool ioopm_add_to_cart(cart_t *cart ,char *merch_name, size_t quantity, db_t *database);

/// @brief frees all allocated memory of all carts in the database
/// @param db the database the carts are stored in
void ioopm_free_all_carts(db_t *db);

/// @brief remove a merch from the shopping cart
/// @param cart to remove merch from
/// @param merch_name to remove
/// @param database The database the cart is stored in
/// @return true if the merch was removed, othervise false(eg, merch was not found)
bool ioopm_remove_from_cart(cart_t *cart ,char *merch_name, db_t *database);


/// @brief calculates the cost of a shopping cart by multiplyting the merch cost with the quantity of the merch in the cart.
/// @param cart the shopping cart to calculate the cost for.
/// @return the cost.
size_t ioopm_calculate_cost(cart_t *cart, db_t *db);

/// @brief returns a list with the id of all carts in the system in integer form
/// @param db the database the carts are stored in
/// @return a list of all ids
ioopm_list_t *ioopm_get_cart_ids(db_t *db);


/// @brief Gets the cart struct from id return null if couldn't find
/// @param cart_id the id of the cart
/// @param db the database the carts are stored in
/// @return cart struct or null
cart_t *ioopm_get_cart(size_t cart_id, db_t *db);