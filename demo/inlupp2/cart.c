#include "cart.h"
#include "iterator.h"
#include "merchendise.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>

#define int_elem(x) \
    (elem_t) { .integer = (x) }
#define t_elem(x) \
    (elem_t) { .t = (x) }
#define ptr_elem(x) \
    (elem_t) { .void_pointer = (x) }
#define string_elem(x) \
    (elem_t) { .string = (x) }
#define get_cart(x) \
    ((cart_t *)(x->void_pointer))


cart_t *ioopm_create_cart(db_t *db)
{
    cart_t *cart = calloc(1, sizeof(cart_t));
    ioopm_hash_table_t *cart_ht = ioopm_hash_table_create(ioopm_hash_int_func, ioopm_int_eq_func, ioopm_ptr_eq_func);

    cart->cart_ht = cart_ht;
    cart->cart_id = db->carts_created;
    db->carts_created += 1;

    ioopm_linked_list_prepend(db->carts_list, ptr_elem(cart));
    return cart;
}

void ioopm_free_all_carts(db_t *db)
{
    ioopm_list_iterator_t *cart_iter = ioopm_list_iterator(db->carts_list);
    elem_t *cart_storage = &(ptr_elem(NULL));
    while (ioopm_iterator_current(cart_iter, &(cart_storage)))
    {
        cart_t *current_cart = get_cart(cart_storage);
        ioopm_hash_table_destroy(current_cart->cart_ht);
        free(current_cart);
        if (!ioopm_iterator_has_next(cart_iter))
        {
            ioopm_iterator_destroy(cart_iter);
            return;
        }
        ioopm_iterator_next(cart_iter, &(cart_storage));
    }
    ioopm_iterator_destroy(cart_iter);
}

void ioopm_remove_cart(cart_t *cart, db_t *db)
{
    ioopm_list_iterator_t *cart_iter = ioopm_list_iterator(db->carts_list);
    elem_t *cart_storage = &(ptr_elem(NULL));
    int count = 0;
    while (ioopm_iterator_current(cart_iter, &(cart_storage)))
    {
        cart_t *current_cart = cart_storage->void_pointer;
        if (current_cart == cart)
        {
            ioopm_linked_list_remove(db->carts_list, count, &(cart_storage));
            break;
        }
        count++;
        if (ioopm_iterator_has_next(cart_iter))
        {
            ioopm_iterator_next(cart_iter, &cart_storage);
        }
        else
        {
            break;
        }
    }
    ioopm_hash_table_destroy(cart->cart_ht);
    ioopm_iterator_destroy(cart_iter);
    free(cart);
}

bool ioopm_add_to_cart(cart_t *cart, char *merch_name, size_t quantity, db_t *database)
{
    elem_t merch = ptr_elem(NULL);
    bool has_merch = ioopm_hash_table_lookup(database->merch_ht, string_elem(merch_name), &merch);
    if (has_merch)
    {
        bool in_cart = ioopm_hash_table_lookup(cart->cart_ht, merch, &string_elem("ignore"));
        if (in_cart)
        {
            puts("merchendise allredy in cart, quantity updated");
            ioopm_hash_table_insert(cart->cart_ht, merch, int_elem(quantity));
            return true;
        }
        else
        {
            if (((merch_t *)(merch.void_pointer))->available < quantity)
            {
                puts("Too few in stock");
                return false;
            }
            ((merch_t *)(merch.void_pointer))->available -= quantity;
            ioopm_hash_table_insert(cart->cart_ht, merch, int_elem(quantity));
            return true;
        }
    }
    puts("merchendise not found.");
    return false;
}

bool ioopm_remove_from_cart(cart_t *cart, char *merch_name, db_t *database)
{
    elem_t merch = ptr_elem(NULL);
    bool has_merch = ioopm_hash_table_lookup(database->merch_ht, string_elem(merch_name), &merch);
    if (has_merch)
    {
        int quantity = 0;
        bool in_cart = ioopm_hash_table_lookup(cart->cart_ht, merch, &int_elem(quantity));
        if (!in_cart)
        {
            puts("mechendise not in cart.");
            return false;
        }
        else
        {
            ((merch_t *)(merch.void_pointer))->available += quantity;
            bool sucess = ioopm_hash_table_remove(cart->cart_ht, merch, &string_elem("ignore"));
            if (sucess)
            {
                return true;
            }
            else
            {
                puts("remove was unsucessfull, item still in cart");
                return false;
            }
        }
    }
    return false;
}

size_t ioopm_calculate_cost(cart_t *cart, db_t *db){

    ioopm_hash_table_t *cart_ht = cart->cart_ht;
    ioopm_list_t *merch = ioopm_hash_table_keys(cart_ht);
    ioopm_list_t *quanteties = ioopm_hash_table_values(cart_ht);
    size_t cost = 0;

    elem_t *quantity_storage = &(int_elem(1));
    elem_t *merch_storage = &(int_elem(1));

    ioopm_list_iterator_t *merch_name_iter = ioopm_list_iterator(merch);
    ioopm_list_iterator_t *quantity_iter = ioopm_list_iterator(quanteties);

    if (ioopm_iterator_current(merch_name_iter, &quantity_storage) == false && ioopm_iterator_current(quantity_iter, &merch_storage) == false)
    {

        ioopm_iterator_destroy(merch_name_iter);
        ioopm_iterator_destroy(quantity_iter);
        ioopm_linked_list_destroy(merch);
        ioopm_linked_list_destroy(quanteties);
        return cost;
    }

    while (ioopm_iterator_current(merch_name_iter, &(merch_storage)) && ioopm_iterator_current(quantity_iter, &(quantity_storage)))
    {
        char *merch_name = ((merch_t *)(merch_storage->void_pointer))->name;
        merch_t *merch = ioopm_lookup_merch_ht(merch_name, db);
        size_t sum = (quantity_storage->integer) * (merch->price);
        cost += sum;

        if (!ioopm_iterator_has_next(merch_name_iter) || !ioopm_iterator_has_next(quantity_iter))
        {
            break;
        }
        ioopm_iterator_next(merch_name_iter, &(merch_storage));
        ioopm_iterator_next(quantity_iter, &(quantity_storage));
    }

    ioopm_iterator_destroy(merch_name_iter);
    ioopm_iterator_destroy(quantity_iter);
    ioopm_linked_list_destroy(merch);
    ioopm_linked_list_destroy(quanteties);

    return cost;
}

ioopm_list_t *ioopm_get_cart_ids(db_t *db)
{
    ioopm_list_t *cart_ids = ioopm_linked_list_create(ioopm_int_eq_func);

    elem_t cart;
    elem_t *cart_storage = &cart;

    int no_carts = ioopm_linked_list_size(db->carts_list);
    for(int i = 0; i < no_carts; i++){

        ioopm_linked_list_get(db->carts_list, i, &cart_storage);
        cart_t *current_cart = (cart_t *)cart_storage->void_pointer;
        ioopm_linked_list_append(cart_ids, t_elem(current_cart->cart_id));
    }
    return cart_ids;
}

cart_t *ioopm_get_cart(size_t cart_id, db_t *db)
{
    if (db == NULL)
    {
        puts("INVALID database");
        return NULL;
    }
    ioopm_list_iterator_t *iter = ioopm_list_iterator(db->carts_list);
    elem_t cart;
    elem_t *cart_storage = &cart;

    if(ioopm_iterator_current(iter, &cart_storage)){

        if(get_cart(cart_storage)->cart_id == cart_id){   
            ioopm_iterator_destroy(iter);
            return get_cart(cart_storage);}

        while (ioopm_iterator_has_next(iter)){
            ioopm_iterator_next(iter, &cart_storage);

            if(get_cart(cart_storage)->cart_id == cart_id){  
                 
                ioopm_iterator_destroy(iter);
                return get_cart(cart_storage);}
        }
    }
    ioopm_iterator_destroy(iter);
    return NULL;
}