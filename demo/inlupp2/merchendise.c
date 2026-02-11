#include "merchendise.h"
#include "iterator.h"
#include "shelf.h"
#include "cart.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#define int_elem(x) \
    (elem_t) { .integer = (x) }
#define ptr_elem(x) \
    (elem_t) { .void_pointer = (x) }
#define string_elem(x) \
    (elem_t) { .string = (x) }

ioopm_hash_table_t *ioopm_get_merch_table(db_t *database)
{
    return database->merch_ht;
}

ioopm_hash_table_t *ioopm_create_merch_ht()
{
    ioopm_hash_table_t *merch_ht = ioopm_hash_table_create(ioopm_string_hash, ioopm_ptr_eq_func, ioopm_string_eq_func);
    return merch_ht;
}

static void destroy_shelf(shelf_t *shelf)
{
    free(shelf->name);
    free(shelf);
}

// Can be used for apply to all,
static void remove_from_shelf(int ignore, elem_t *shelf_name, void *shelf_ht)
{
    (void)ignore;
    elem_t shelf;
    ioopm_hash_table_remove(shelf_ht, *shelf_name, &shelf);
    destroy_shelf((shelf_t *)shelf.void_pointer);
}

// removes merch from all shelfs it is in
static void remove_from_stock(merch_t *merch, db_t *database)
{
    ioopm_list_t *shelf_list = merch->location;
    ioopm_linked_list_apply_to_all(shelf_list, remove_from_shelf, database->shelf_ht);
}

merch_t *ioopm_lookup_merch_ht(char *merch_name, db_t *db)
{
    bool has_merch = ioopm_hash_table_has_key(db->merch_ht, string_elem(merch_name));
    assert(has_merch && "merch not in merch_ht");
    elem_t merch_elem;
    ioopm_hash_table_lookup(db->merch_ht, string_elem(merch_name), &merch_elem);
    merch_t *merch = merch_elem.void_pointer;
    return merch;
}

static void free_location_names(int key, elem_t *value, void *extra){
    (void) key;
    (void) extra;
    free(value->string);
}

static void free_merch(elem_t key, elem_t *value, void *extra)
{
    (void) key;
    (void) extra;
    merch_t *merch = value->void_pointer;

    free(merch->name);
    free(merch->description);
    ioopm_linked_list_apply_to_all(merch->location, free_location_names, NULL);
    ioopm_linked_list_destroy(merch->location);

    free(merch);
}

void ioopm_merch_ht_destroy(ioopm_hash_table_t *merch_ht)
{
    ioopm_hash_table_apply_to_all(merch_ht, free_merch, NULL);
    ioopm_hash_table_destroy(merch_ht);
}

static merch_t *create_merch(char *name, char *description, size_t price)
{
    merch_t *merch = calloc(1, sizeof(merch_t));
    merch->name = name;
    if (description)
    {
        merch->description = strdup(description);
    }
    else
    {
        merch->description = NULL;
    }
    merch->price = price;
    merch->in_stock = false;
    merch->location = ioopm_linked_list_create(ioopm_string_eq_func);
    return merch;
}

bool ioopm_add_merchendise(char *name, char *description, size_t price, db_t *database)
{
    if (name && description && database && price && !ioopm_hash_table_has_key(database->merch_ht, string_elem(name)))
    {
        char *new_name = strdup(name);
        merch_t *new_merch = create_merch(new_name, description, price);
        ioopm_hash_table_insert(database->merch_ht, string_elem(new_name), ptr_elem(new_merch));
        return true;
    }
    puts("Invalid input or merch already exist");
    return false;
}

static int cmpstringp(const void *p1, const void *p2)
{
    return strcmp(*(char *const *)p1, *(char *const *)p2);
}

static void ioopm_arr_sort_alphabetical(char *string[], size_t no_keys)
{
    qsort(string, no_keys, sizeof(char *), cmpstringp);
}

char **ioopm_merch_to_str_arr(db_t *database, size_t *size)
{
    assert(database && "ht is null");

    ioopm_list_t *list = ioopm_hash_table_keys(database->merch_ht);
    ioopm_list_iterator_t *iter = ioopm_list_iterator(list);
    char **arr = calloc(list->size, sizeof(char *));
    size_t count = 0;

    char *key;
    char **key_storage = &key;
    if (ioopm_iterator_current(iter, (elem_t **)&key_storage))
    {
        arr[count] = *key_storage;
        count += 1;
        while (ioopm_iterator_has_next(iter))
        {
            ioopm_iterator_next(iter, (elem_t **)&key_storage);
            arr[count] = *(key_storage);
            count += 1;
        }
    }
    ioopm_iterator_destroy(iter);
    ioopm_linked_list_destroy(list);
    ioopm_arr_sort_alphabetical(arr, count);

    *size = count;
    return arr;
}

static void remove_from_carts(db_t *db, merch_t *merch){
    ioopm_list_t *carts = db->carts_list;
    ioopm_list_iterator_t *cart_iter = ioopm_list_iterator(carts);
    elem_t *cart_storage = &(ptr_elem(NULL));

    while(ioopm_iterator_current(cart_iter, &(cart_storage)))
    {
        cart_t *current_cart = cart_storage->void_pointer;

        if(ioopm_hash_table_has_key(current_cart -> cart_ht, ptr_elem(merch))){
            ioopm_hash_table_remove(current_cart -> cart_ht, ptr_elem(merch), &(ptr_elem(NULL)));
        }
        if(!ioopm_iterator_has_next(cart_iter)){
            ioopm_iterator_destroy(cart_iter);
            return;
        }
        ioopm_iterator_next(cart_iter, &(cart_storage));
       }
    ioopm_iterator_destroy(cart_iter);
}

bool ioopm_remove_merchendise(db_t *database, char *name)
{
    /// NULL CHECK
    if (database && name)
    {
        elem_t entry = {.void_pointer = NULL};
        if (ioopm_hash_table_remove(database->merch_ht, string_elem(name), &entry))
        {
            merch_t *merch = (merch_t *)entry.void_pointer;
            if (merch->in_stock)
            {
                remove_from_stock(merch, database);
            };
            remove_from_carts(database, merch);

            free(merch->name);
            free(merch->description);
            
            ioopm_linked_list_apply_to_all(merch->location, free_location_names, NULL);
            ioopm_linked_list_destroy(merch->location);
            free(merch);
            return true;
        }
        puts("Couldn't find merchendise");
        return false;
    }
    puts("Invalid name or database");
    return false;
}

static void replace_merch(merch_t *merch, char *new_name, char *new_description, size_t new_price)
{
    if (new_name)
    {
        free(merch->name);
        merch->name = strdup(new_name);
    }
    if (new_description)
    {
        free(merch->description);
        merch->description = strdup(new_description);
    }
    if (new_price)
    {
        merch->price = new_price;
    }
}

bool ioopm_edit_merchendise(char *name, char *new_name, char *new_description, size_t new_price, db_t *database)
{
    if (name)
    {
        elem_t entry = {.void_pointer = NULL};
        if (!new_name || (ioopm_hash_table_has_key(database->merch_ht, string_elem(new_name)) && strcmp(name, new_name) != 0))
        {
            puts("New name already exsist in database");
            return false;
        }
        else if (ioopm_hash_table_remove(database->merch_ht, string_elem(name), &entry))
        {
            merch_t *merch = (merch_t *)entry.void_pointer;
            replace_merch(merch, new_name, new_description, new_price);
            ioopm_hash_table_insert(database->merch_ht, string_elem(merch->name), ptr_elem(merch));
            return true;
        }
    }
    puts("Invalid merch");
    return false;
}


