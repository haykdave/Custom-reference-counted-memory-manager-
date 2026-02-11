#pragma once
#include "webstore.h"
#include "hash_table.h"

void ioopm_ui_add_merch(db_t *database);
void ioopm_ui_list_merchendise(db_t *database);
void ioopm_ui_remove_merch(db_t *database);
void ioopm_ui_edit_merch(db_t *database);
void ioopm_ui_show_stock(db_t *database);
void ioopm_ui_replenish(db_t *database);
void ioopm_ui_create_cart(db_t *database);
void ioopm_ui_remove_cart(db_t *database);
void ioopm_ui_add_to_cart(db_t *database);
void ioopm_ui_remove_from_cart(db_t *database);
void ioopm_ui_calculate_cost(db_t *database);
void ioopm_ui_checkout(db_t *database);
void ioopm_ui_quit(db_t *database);