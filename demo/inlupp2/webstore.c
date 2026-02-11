#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include "iterator.h"
#include <ctype.h>
#include <assert.h>
#include "webstore.h"
#include "shelf.h"
#include "merchendise.h"
#include "utils.h"
#include "linked_list.h"
#include "hash_table.h"
#include "cart.h"

#define int_elem(x) \
    (elem_t) { .integer = (x) }
#define ptr_elem(x) \
    (elem_t) { .void_pointer = (x) }
#define string_elem(x) \
    (elem_t) { .string = (x) }


db_t *ioopm_database_create(ref_count_t *rfc, function1_t db_destructor)
{
    db_t *db = allocate(sizeof(db_t), db_destructor, rfc);
    db->merch_ht = ioopm_create_merch_ht();
    retain(db->merch_ht, rfc);
    db->shelf_ht = ioopm_create_shelf_ht();
    retain(db->shelf_ht, rfc);
    db->carts_list = ioopm_linked_list_create(ioopm_string_eq_func);
    retain(db->carts_list, rfc);
    db->ref_count = rfc;
    db->carts_created = 0;
    return db;
}
//use realese(db) 
// void ioopm_database_destroy(db_t *db)
// {
//     ioopm_merch_ht_destroy(db->merch_ht);
//     ioopm_destroy_shelf_ht(db->shelf_ht);
//     ioopm_free_all_carts(db);
//     ioopm_linked_list_destroy(db->carts_list);
//     free(db);
// }


bool ioopm_replenish(char *shelf_name, merch_t *merch, size_t quantity, db_t *db){
    if(!ioopm_is_shelf_name(shelf_name)){
        printf("%s is not a shelf name", shelf_name);
        return false;
    }

    bool has_shelf = ioopm_hash_table_has_key(db->shelf_ht, string_elem(shelf_name));
    bool has_merch = ioopm_hash_table_has_key(db->merch_ht, string_elem(merch->name));
    
    if(has_merch) {
        
        if(has_shelf){
            shelf_t *shelf_pointer = ioopm_lookup_shelf_ht(shelf_name, db);
            shelf_t shelf = *shelf_pointer;
            merch_t *merch_on_shelf = shelf.merch;

            if(merch_on_shelf == merch){
                shelf_pointer->quantity += quantity;
                return true;

            }else{
                puts("shelf and merch do no correspond");
                return false;
            }
        }else{
            bool sucess = ioopm_new_shelf(shelf_name, quantity, merch, db);
            if(sucess){
                ioopm_linked_list_append(merch->location, string_elem(strdup(shelf_name)));
                return true;
            }else{
                return false;
            }
        }

    }else{
        puts("wrong input, merch does not exist!");
        return false;
    }

}



size_t ioopm_merch_hash(elem_t key)
{
    return ioopm_string_hash(string_elem(((merch_t *)key.void_pointer)->name));
}


//functionen tar in en pekare till quantity, om quantity är mindre än antalet merch på location så minskar antalet merch och sätter quantity till 0,
//annars sätts merch till 0 och quantity till quantity minus merch
static void lessen_merch(ioopm_list_t *shelf_name_list, size_t quantity_to_buy, db_t *db){
    size_t number_of_locations = ioopm_linked_list_size(shelf_name_list);
    //elem_t *shelf_elem_ptr = &(ptr_elem(NULL));
    elem_t *shelf_elem_str = &(string_elem(""));
    for(size_t l = 0; l < number_of_locations; l++){
        if(quantity_to_buy == 0){
            return;
        }else{
            bool has_shelf = ioopm_linked_list_get(shelf_name_list, l, &shelf_elem_str);
            assert(has_shelf && "could not get shelf from merch location list");
            char *shelf_name = shelf_elem_str->string;  
            shelf_t *shelf = ioopm_lookup_shelf_ht(shelf_name, db);

            if(quantity_to_buy >= shelf->quantity){ //om mängden kunden vill köpa är större än vad som finns på platsen
                //tömm platsen, minska mängden kunden vill köpa
                size_t quantity_on_shelf = shelf->quantity;
                quantity_to_buy -= quantity_on_shelf;
                shelf->quantity = 0;

            }else{ // om den finns mer på platsen än vad kunden vill köpa
                //minska på platsen, sätt mängden som kunden vill köpa till 0
                shelf->quantity -= quantity_to_buy;
                quantity_to_buy = 0;
            }


        }
    }
}

void ioopm_checkout(cart_t *cart, db_t *db){
    ioopm_hash_table_t *cart_ht = cart->cart_ht;
    ioopm_list_t *merch = ioopm_hash_table_keys(cart_ht); 
    ioopm_list_t *quanteties = ioopm_hash_table_values(cart_ht);

    elem_t *merch_storage = &(string_elem(""));
    elem_t *quantity_storage = &(int_elem(1));
    if(ioopm_linked_list_is_empty(merch) && ioopm_linked_list_is_empty(quanteties)) {
        ioopm_linked_list_destroy(merch);
        ioopm_linked_list_destroy(quanteties);
        return;
    }

    for(int i = 0; i < (int) ioopm_linked_list_size(merch); i ++ ){
        bool has_merch = ioopm_linked_list_get(merch, i, &(merch_storage));
        bool has_quantity = ioopm_linked_list_get(quanteties, i, &(quantity_storage));

        assert(has_merch && has_quantity && "could not get merch or quantity from cart lists");
        char *merch_name = ((merch_t *)(merch_storage->void_pointer))->name;
        merch_t *merch = ioopm_lookup_merch_ht(merch_name, db);
        size_t no_merch = (size_t) quantity_storage->integer;

        ioopm_list_t *merch_locations = merch->location;
        lessen_merch(merch_locations, no_merch, db);

    }
    ioopm_linked_list_destroy(merch);
    ioopm_linked_list_destroy(quanteties);
    ioopm_remove_cart(cart, db);
}
