#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include "cart.h"
#include "iterator.h"
#include "merchendise.h"
#include "hash_table_demo.h"
#include "../../src/ref_count.h"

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

cart_t 
*ioopm_create_cart(db_t *db)
{
    cart_t *cart = allocate(sizeof(cart_t), NULL, db->ref_count);
    ioopm_hash_table_t *cart_ht = ioopm_hash_table_create(db->ref_count, ioopm_hash_int_func,
                                                          ioopm_int_eq_func, ioopm_ptr_eq_func);
    retain(cart_ht, db->ref_count);
    cart->cart_ht = cart_ht;
    cart->cart_id = db->carts_created;
    db->carts_created += 1;
    ioopm_linked_list_append(db->carts_list, ptr_elem(cart), db->ref_count);
    return cart;
}

void 
ioopm_free_all_carts(db_t *db)
{
    ioopm_list_iterator_t *cart_iter = ioopm_list_iterator(db->carts_list, db->ref_count);
    retain(cart_iter, db->ref_count);

    elem_t *cart_storage = &(ptr_elem(NULL));
    while (ioopm_iterator_current(cart_iter, &(cart_storage)))
    {
        cart_t *current_cart = get_cart(cart_storage);
        release(current_cart->cart_ht, db->ref_count);
        release(current_cart, db->ref_count);
        if (!ioopm_iterator_has_next(cart_iter))
        {
            release(cart_iter, db->ref_count);
            return;
        }
        ioopm_iterator_next(cart_iter, &(cart_storage));
    }
    release(cart_iter, db->ref_count);
}

void 
ioopm_remove_cart(cart_t *cart, db_t *db)
{
    ioopm_list_iterator_t *cart_iter = ioopm_list_iterator(db->carts_list, db->ref_count);
    retain(cart_iter, db->ref_count);

    elem_t *cart_storage = &(ptr_elem(NULL));
    int count = 0;
    while (ioopm_iterator_current(cart_iter, &(cart_storage)))
    {
        cart_t *current_cart = cart_storage->void_pointer;
        if (current_cart == cart)
        {
            ioopm_linked_list_remove(db->carts_list, count, &(cart_storage), db->ref_count);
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
    // Cart is released by link_destructor when the link is removed
    // Do not release cart or cart_ht here as they are freed by link_destructor
    release(cart_iter, db->ref_count);
}

bool 
ioopm_add_to_cart(cart_t *cart, char *merch_name, size_t quantity, db_t *db)
{
    elem_t merch = ptr_elem(NULL);
    bool has_merch = ioopm_hash_table_lookup(db->merch_ht, string_elem(merch_name), &merch);
    if (has_merch)
    {
        bool in_cart = ioopm_hash_table_lookup(cart->cart_ht, merch, &string_elem("ignore"));
        if (in_cart)
        {
            puts("merchendise allredy in cart, quantity updated");

            ioopm_hash_table_insert(cart->cart_ht, merch, int_elem(quantity), db->ref_count);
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

            ioopm_hash_table_insert(cart->cart_ht, merch, int_elem(quantity), db->ref_count);
            return true;
        }
    }
    puts("merchendise not found.");
    return false;
}

bool 
ioopm_remove_from_cart(cart_t *cart, char *merch_name, db_t *db)
{
    elem_t merch = ptr_elem(NULL);
    bool has_merch = ioopm_hash_table_lookup(db->merch_ht, string_elem(merch_name), &merch);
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
            bool sucess = ioopm_hash_table_remove(cart->cart_ht, db->ref_count, merch, &string_elem("ignore"));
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

size_t 
ioopm_calculate_cost(cart_t *cart, db_t *db)
{
    ioopm_hash_table_t *cart_ht = cart->cart_ht;
    ioopm_list_t *merch = ioopm_hash_table_keys(cart_ht, db->ref_count);
    retain(merch, db->ref_count);
    ioopm_list_t *quanteties = ioopm_hash_table_values(cart_ht, db->ref_count);
    retain(quanteties, db->ref_count);
    size_t cost = 0;
    elem_t *quantity_storage = &(int_elem(1));
    elem_t *merch_storage = &(int_elem(1));
    ioopm_list_iterator_t *merch_name_iter = ioopm_list_iterator(merch, db->ref_count);
    retain(merch_name_iter, db->ref_count);
    ioopm_list_iterator_t *quantity_iter = ioopm_list_iterator(quanteties, db->ref_count);
    retain(quantity_iter, db->ref_count);
    if (ioopm_iterator_current(merch_name_iter, &quantity_storage) == false && ioopm_iterator_current(quantity_iter, &merch_storage) == false)
    {
        release(merch_name_iter, db->ref_count);
        release(quantity_iter, db->ref_count);
        release(merch, db->ref_count);
        release(quanteties, db->ref_count);
        return cost;
    }
    while (ioopm_iterator_current(merch_name_iter, &(merch_storage)) && ioopm_iterator_current(quantity_iter, &(quantity_storage)))
    {
        char *merch_name = ((merch_t *)(merch_storage->void_pointer))->name;
        merch_t *current_merch = ioopm_lookup_merch_ht(merch_name, db);
        size_t sum = (quantity_storage->integer) * (current_merch->price);
        cost += sum;
        if (!ioopm_iterator_has_next(merch_name_iter) || !ioopm_iterator_has_next(quantity_iter))
        {
            break;
        }
        ioopm_iterator_next(merch_name_iter, &(merch_storage));
        ioopm_iterator_next(quantity_iter, &(quantity_storage));
    }
    release(merch_name_iter, db->ref_count);
    release(quantity_iter, db->ref_count);
    release(merch, db->ref_count);
    release(quanteties, db->ref_count);
    return cost;
}

ioopm_list_t 
*ioopm_get_cart_ids(db_t *db)
{
    if (db == NULL || db->carts_list == NULL)
    {
        return ioopm_linked_list_create(ioopm_int_eq_func, db ? db->ref_count : NULL);
    }

    ioopm_list_t *cart_ids = ioopm_linked_list_create(ioopm_int_eq_func, db->ref_count);
    elem_t cart;
    elem_t *cart_storage = &cart;
    int no_carts = ioopm_linked_list_size(db->carts_list);
    for (int i = 0; i < no_carts; i++)
    {
        if (!ioopm_linked_list_get(db->carts_list, i, &cart_storage))
        {
            continue;
        }

        void *cart_ptr = cart_storage->void_pointer;
        if (cart_ptr == NULL || !ref_contains(cart_ptr, db->ref_count))
        {
            continue;
        }

        cart_t *current_cart = (cart_t *)cart_ptr;
        ioopm_linked_list_append(cart_ids, t_elem(current_cart->cart_id), db->ref_count);
    }
    return cart_ids;
}

cart_t 
*ioopm_get_cart(size_t cart_id, db_t *db)
{
    if (db == NULL)
    {
        puts("INVALID database");
        return NULL;
    }

    if (db->carts_list == NULL || ioopm_linked_list_is_empty(db->carts_list))
    {
        return NULL;
    }

    ioopm_list_iterator_t *iter = ioopm_list_iterator(db->carts_list, db->ref_count);
    retain(iter, db->ref_count);
    elem_t cart;
    elem_t *cart_storage = &cart;
    if (ioopm_iterator_current(iter, &cart_storage))
    {
        cart_t *current = get_cart(cart_storage);
        if (current != NULL && ref_contains(current, db->ref_count) && current->cart_id == cart_id)
        {
            release(iter, db->ref_count);
            return current;
        }
        while (ioopm_iterator_has_next(iter))
        {
            ioopm_iterator_next(iter, &cart_storage);
            current = get_cart(cart_storage);
            if (current != NULL && ref_contains(current, db->ref_count) && current->cart_id == cart_id)
            {
                release(iter, db->ref_count);
                return current;
            }
        }
    }
    release(iter, db->ref_count);
    return NULL;
}