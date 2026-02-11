#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
#include "hash_table.h"
#include "utils.h"
#include "webstore.h"
#include "webstore_ui.h"
#include "merchendise.h"
#include "shelf.h"
#include "cart.h"
#include "iterator.h"

#define int_elem(x) (elem_t) { .integer=(x) }
#define ptr_elem(x) (elem_t) { .void_pointer=(x) }
#define string_elem(x) (elem_t) { .string=(x) }


void ioopm_ui_add_merch(db_t *database)
{
    char *name = NULL;
    char *desc = NULL;
    size_t price = 0;
    name = ask_question_string("Name:\n");
    desc = ask_question_string("Description:\n");
    price = ask_question_size("Price:\n");
    if (ioopm_add_merchendise(name, desc, price, database))
    {
        puts("Merchendise added");
    }
    else
    {
        puts("Merchendise could not be added");
    }
    free(name);
    free(desc);
}


static void list_merchendise(char **merch_arr, size_t number_of_merch){
    size_t count = 0;
    while (count < number_of_merch)
    {
        printf("%s \n", merch_arr[count]);
        count += 1;
        if (count % 20 == 0)
        {
            char *answer = ask_question_string("Do you want to se more merch? Y/N\n");
            if (strcmp(answer, "N") == 0)
            {
                free(answer);
                break;
            }
            free(answer);
        }
    }
}

// This should list all items in the store. Items should preferably (soft requirement)
// be printed in alphabetical order on their names. Because there may be more things in
// the database than might fit on a screen, items
// should be printed 20 at a time, and the user is asked to continue listing (if possible) or return to the main menu.
void ioopm_ui_list_merchendise(db_t *database)
{
    size_t number_of_merch = 0;
    char **merch_arr = ioopm_merch_to_str_arr(database, &number_of_merch);
    list_merchendise(merch_arr, number_of_merch);
    free(merch_arr);
}

void ioopm_ui_remove_merch(db_t *database)
{
    char *name = ask_question_string("Name of merchendise to remove:\n");
    printf("Are you sure you want to remove %s?", name);
    char confirm = toupper(ask_question_char("[Y]\n"));
    if (confirm == 'Y')
    {
        if (ioopm_remove_merchendise(database, name))
        {
            puts("Merchendise removed");
        }
        else
        {
            puts("Merchendise not found");
        }
    }
    free(name);
}

void ioopm_ui_edit_merch(db_t *database)
{
    char *name = ask_question_string("Name of merchendise:\n");
    char *new_name = ask_question_string("New name (or enter \"skip\" to keep current):\n");
    char *new_desc = ask_question_string("New description (or enter \"skip\" to keep current):\n");
    size_t new_price = ask_question_int("New price (or 0 to keep current):\n");
    if (strcmp(new_name, "skip") == 0)
    {
        new_name = NULL;
    }
    if (strcmp(new_name, "skip") == 0)
    {
        new_desc = NULL;
    }
    if (ioopm_edit_merchendise(name, new_name, new_desc, new_price, database))
    {
        puts("Merchendise edited");
    }
    else
    {
        puts("Merchendise not found or new name already exists");
    }
    free(name);
    free(new_desc);
    free(new_name);
}

static void print_stock(merch_t *merch, db_t *db){
    printf("%s:", merch->name);
    elem_t *storage = &(ptr_elem(NULL));
    ioopm_list_t *locations = merch->location;

    for(size_t i = 0;i < ioopm_linked_list_size(locations); i ++){
        ioopm_linked_list_get(locations, i, &storage);
        char *shelf_name = storage->string;
        shelf_t *shelf = ioopm_lookup_shelf_ht(shelf_name, db); 
        printf("[%s, %d]", shelf->name, (int) shelf->quantity);
    }
    puts("");

}

void ioopm_ui_show_stock(db_t *db) {
    ioopm_hash_table_t *merch_ht = db->merch_ht;
    ioopm_ui_list_merchendise(db);
    char* merch_name = ask_question_string("Which merch do you want to se stock of?:");
    elem_t *merch_storage = &(string_elem(""));

    bool has_merch = ioopm_hash_table_lookup(merch_ht, string_elem(merch_name), merch_storage);
    if(has_merch){
        merch_t *merch = ioopm_lookup_merch_ht(merch_name, db);
        print_stock(merch, db);
    }else{
        printf("Merch %s does not exist!\n", merch_name);
    }
    free(merch_name);
}



static char *ask_question_shelf(char *question)
{
    char *answer = NULL;
    bool get_answer = true;
    while (get_answer)
    {
        answer = ask_question_string(question);
        if(!ioopm_is_shelf_name(answer)){
            free(answer);
        }else{
            get_answer = false;
        }

    }
    return answer;
}

void ioopm_ui_replenish(db_t *database)
{
    char *shelf_name = ask_question_shelf("Shelf name (ex B12):\n");
    char *merch_name = ask_question_string("Merchendise name:\n");
    int quantity = ask_question_int("Quantity:\n");
    merch_t *merch = NULL;
    if(ioopm_hash_table_has_key(database->merch_ht, string_elem(merch_name))){
         merch = ioopm_lookup_merch_ht(merch_name, database);
        if(ioopm_replenish(shelf_name, merch, quantity, database)){
        puts("Replenish successful");
    } else {
        puts("Replenish failed");
    }
    } else {
        puts("Merchendise not found");
    }
    free(shelf_name);
    free(merch_name);
}
void ioopm_ui_create_cart(db_t *db)
{   
    cart_t *cart = ioopm_create_cart(db);
    if (cart != NULL)
    {
        size_t current_cart_id = db->carts_created - 1;
        printf("Cart created with ID: %d \n", (int) current_cart_id);
    }
    else
    {
        puts("Failed to create cart.");
    }
}

static void list_carts(db_t *database)
{
    ioopm_list_t *cart_ids = ioopm_get_cart_ids(database);
    elem_t *id = &int_elem(0);
    for(int i = 0; i< (int) cart_ids->size; i++){
        ioopm_linked_list_get(cart_ids, i, &id);
         printf("Cart ID: %i\n", id->integer);
    }
    ioopm_linked_list_destroy(cart_ids);
}

static cart_t *select_cart(db_t *db){
    cart_t *cart = NULL;
    while(!cart && ioopm_linked_list_size(db->carts_list)>0){
        list_carts(db);
        int cart_id = ask_question_int("Enter cart ID:\n");
        cart = ioopm_get_cart(cart_id, db);
    }
    return cart;
}

void ioopm_ui_remove_cart(db_t *database)
{   
    if(ioopm_linked_list_is_empty(database->carts_list)){
        puts("no carts created yet");
        return;
    }
    cart_t *cart = select_cart(database);
    printf("Want to remove cart %d?", (int)cart->cart_id);
    if(cart && 'Y' == toupper(ask_question_char("[Y]\n"))){
        ioopm_remove_cart(cart, database);
    }
    else{
        puts("Invalid");
    }
    
}

static char *select_merch(db_t *database){
    size_t number_of_merch = 0;
    char **merch_arr = ioopm_merch_to_str_arr(database, &number_of_merch);
    list_merchendise(merch_arr, number_of_merch);
    if(number_of_merch == 0) {
        puts("No items");
        free(merch_arr);
        return NULL;
    }
    char *merch_name = ask_question_string("Merchendise name:\n");
    if(!ioopm_hash_table_has_key(database->merch_ht, string_elem(merch_name))){
        puts("Invalid name");
        free(merch_arr);
        free(merch_name);
        return NULL;
    };
    free(merch_arr);
    return merch_name;
}

void ioopm_ui_add_to_cart(db_t *database) {
    cart_t *cart = select_cart(database);
    if(cart){
        char *merch = select_merch(database);
        if(merch){
            size_t quantity = ask_question_size("How much:\n");
            ioopm_add_to_cart(cart, merch, quantity, database);
            free(merch);
        }
    }
    else puts("Couldn't find cart");
}

void ioopm_ui_remove_from_cart(db_t *db) {
    if(ioopm_linked_list_is_empty(db->carts_list)){
        puts("no carts created yet");
        return;
    }
    cart_t *cart = select_cart(db);
    if(cart){
        char *merch = select_merch(db);
        if(merch){
            if(ioopm_remove_from_cart(cart, merch, db)){
                puts("Removed");
            }
            free(merch);
        }
    }
    else puts("Couldn't find cart");
}

void ioopm_ui_calculate_cost(db_t *db) {
    if(ioopm_linked_list_is_empty(db->carts_list)) {
        puts("no carts created yet");
        return;
    }
    cart_t *cart = select_cart(db);
    size_t cost = ioopm_calculate_cost(cart, db);
    printf("Cost of cart %d is: %d.\n", (int) cart->cart_id, (int) cost);
}

void ioopm_ui_checkout(db_t *db) {
    if(ioopm_linked_list_is_empty(db->carts_list)) {
        puts("no carts created yet");
        return;
    }
    cart_t *cart = select_cart(db);
    size_t cost = ioopm_calculate_cost(cart, db);
    printf("Cost of cart %d is: %d.\n", (int) cart->cart_id, (int) cost);
    ioopm_checkout(cart, db);
}

void ioopm_ui_quit(db_t *database)
{
    puts("Goodbye!");
    ioopm_database_destroy(database);
}