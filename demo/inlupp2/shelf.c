#include "shelf.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <ctype.h>

#define int_elem(x) \
    (elem_t) { .integer = (x) }
#define ptr_elem(x) \
    (elem_t) { .void_pointer = (x) }
#define string_elem(x) \
    (elem_t) { .string = (x) }

shelf_t *ioopm_lookup_shelf_ht(char *shelf_name, db_t *db){
    bool has_shelf = ioopm_hash_table_has_key(db->shelf_ht, string_elem(shelf_name));
    assert(has_shelf && "shelf not in merch_ht");
    elem_t shelf_elem;
    ioopm_hash_table_lookup(db->shelf_ht, string_elem(shelf_name), &shelf_elem);
    shelf_t *shelf = shelf_elem.void_pointer;
    return shelf;
}

ioopm_hash_table_t *ioopm_create_shelf_ht()
{
    ioopm_hash_table_t *shelf_ht = ioopm_hash_table_create(ioopm_string_hash, ioopm_int_eq_func, ioopm_string_eq_func);
    return shelf_ht;
}


static void free_shelf(elem_t key, elem_t *value, void *extra)
{
    (void) key;
    (void) extra;
    shelf_t *shelf = value->void_pointer;
    free(shelf->name);
    free(shelf);
}

void ioopm_destroy_shelf_ht(ioopm_hash_table_t *shelf_ht)
{
    ioopm_hash_table_apply_to_all(shelf_ht, free_shelf, NULL);
    ioopm_hash_table_destroy(shelf_ht);
}


bool ioopm_new_shelf(char *name, size_t quantity, merch_t *merch, db_t *db) {

    if(!ioopm_is_shelf_name(name)){
        printf("%s is not a shelf name", name);
        return false;
    }
    bool has_shelf = ioopm_hash_table_has_key(db->shelf_ht, string_elem(name));
    bool has_merch = ioopm_hash_table_has_key(db->merch_ht, string_elem(merch->name));

    if(has_shelf == true || has_merch == false){
        puts("Can not make shelf, shelf allredy exists or merch does not exist!");
        return false;

    }else{
        char *shelf_name = strdup(name);
        merch->available += quantity;
        
        shelf_t *new_shelf = calloc(1, sizeof(shelf_t));
        new_shelf->name = shelf_name;
        new_shelf->quantity = quantity;
        new_shelf->merch = merch;
        ioopm_hash_table_insert(db->shelf_ht, string_elem(shelf_name), ptr_elem(new_shelf));
        return true;
    }
}

bool ioopm_is_shelf_name(char *shelf)
{
    if (string_length(shelf) <= 2 || string_length(shelf) > 3)
    {
        return false;
    }
    if (isalpha(shelf[0]) && isupper(shelf[0]) && is_number(shelf + 1) && is_number(shelf + 2))
    {
        return true;
    }
    else
    {
        return false;
    }
}