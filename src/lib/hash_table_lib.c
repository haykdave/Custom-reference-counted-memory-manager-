#include "common_lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include "linked_list_lib.h"

static size_t 
int_hash_key_lib (elem_t key)
{
    size_t hash = 42069;
    hash = hash + (key.i * key.i);
    hash = hash * hash;
    return hash;
}

ioopm_hash_table_t 
*ioopm_hash_table_create_lib (ioopm_hash_function *hash_fun, ioopm_eq_function *compare_fun_key, ioopm_eq_function *compare_fun_value)
{
    ioopm_hash_table_t *result = calloc (1, sizeof (ioopm_hash_table_t));
    result->index = 0;
    size_t sizes[] = {17, 31, 67, 127, 257, 509, 1021, 2053, 4099, 8191, 16381};
    memcpy(result->primes, sizes, sizeof (sizes));
    result->buckets = calloc(result->primes[result->index], sizeof(entry_t *));

    result->size = 0;
    result->load_cap = 75;
    result->eq_fun_key = compare_fun_key;
    result->eq_fun_value = compare_fun_value;
    if (hash_fun == NULL)
    {
        result->hash_fun = int_hash_key_lib;
    }
    else
    {
        result->hash_fun = hash_fun;
    }
    return result;
}

void 
ioopm_hash_table_rehash_lib (ioopm_hash_table_t *ht)
{
    size_t old_no_buckets = ht->primes[ht->index];
    entry_t **old_buckets = ht->buckets;

    ht->index += 1;
    ht->buckets = calloc(ht->primes[ht->index], sizeof(entry_t *));
    ht->size = 0;

    for (size_t i = 0; i < old_no_buckets; i++)
    {
        entry_t *entry = old_buckets[i];
        while (entry)
        {
            entry_t *next = entry->next;

            size_t new_bucket = ht->hash_fun(entry->key) % ht->primes[ht->index];

            entry->next = ht->buckets[new_bucket];
            ht->buckets[new_bucket] = entry;

            ht->size += 1;
            entry = next;
        }
    }

    free(old_buckets);
}

static void 
entry_destroy_lib (entry_t *entry)
{
    free(entry);
    return;
}

void 
ioopm_hash_table_clear_lib (ioopm_hash_table_t *ht)
{
    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            entry_t *next_entry = current_entry->next;
            entry_destroy_lib(current_entry);
            current_entry = next_entry;
        }
        ht->buckets[i] = NULL;
    }
    ht->size = 0;
}

void 
ioopm_hash_table_destroy_lib (ioopm_hash_table_t *ht)
{
    ioopm_hash_table_clear_lib(ht);
    free(ht->buckets);
    free(ht);
}

static entry_t 
**find_previous_entry_for_key_lib (entry_t **first_entry, elem_t key, ioopm_eq_function *eq_fun)
{
    if (*first_entry == NULL)
    {
        return first_entry;
    }

    entry_t **cursor = first_entry;

    while (*cursor != NULL)
    {
        if (eq_fun((*cursor)->key, key))
        {
            return cursor;
        }
        cursor = &(*cursor)->next;
    }
    return cursor;
}

static entry_t 
*entry_create_lib (elem_t key, elem_t value, entry_t *next)
{
    entry_t *new_entry = calloc (1, sizeof(entry_t));

    new_entry->key = key;
    new_entry->value = value;
    new_entry->next = next;
    return new_entry;
}

void 
ioopm_hash_table_insert_lib (ioopm_hash_table_t *ht, elem_t key, elem_t value)
{
    // if(ht->size > ht->primes[ht->index] * ht->load_cap / 100)
    // {
    //      ioopm_hash_table_rehash_lib(ht);
    // }

    size_t bucket = ht->hash_fun(key) % ht->primes[ht->index];
    entry_t **entry = find_previous_entry_for_key_lib(&ht->buckets[bucket], key, ht->eq_fun_key);

    if (*entry)
    {
        (*entry)->value = value;
    }
    else
    {
        *entry = entry_create_lib(key, value, NULL);
        ht->size += 1;
    }
}

elem_t 
ioopm_hash_table_lookup_lib (ioopm_hash_table_t *ht, elem_t key, bool *success)
{
    size_t bucket = ht->hash_fun(key) % ht->primes[ht->index];
    entry_t **entry = find_previous_entry_for_key_lib (&ht->buckets[bucket], key, ht->eq_fun_key);

    if (*entry)
    {
        if (success != NULL)
        {
            *success = true;
        }
        return (*entry)->value;
    }
    else
    {
        if (success != NULL)
        {
            *success = false;
        }
        return (elem_t){.b = false};
    }
}

elem_t 
ioopm_hash_table_remove_lib (ioopm_hash_table_t *ht, elem_t key, bool *success)
{
    size_t bucket = ht->hash_fun (key) % ht->primes [ht->index];
    entry_t **entry = find_previous_entry_for_key_lib (&ht->buckets[bucket], key, ht->eq_fun_key);

    if (*entry)
    {
        entry_t *to_remove = *entry;
        elem_t result = to_remove->value;
        *entry = to_remove->next;
        entry_destroy_lib(to_remove);
        ht->size -= 1;
        if (success != NULL)
        {
            *success = true;
        }
        return result;
    }
    else
    {
        if (success != NULL)
        {
            *success = false;
        }
        return (elem_t){.b = false};
    }
}

size_t 
ioopm_hash_table_size_lib (const ioopm_hash_table_t *ht)
{
    return ht->size;
}

size_t 
ioopm_hash_table_no_buckets_lib (const ioopm_hash_table_t *ht)
{
    return ht->primes[ht->index];
}

bool 
ioopm_hash_table_is_empty_lib (const ioopm_hash_table_t *ht)
{
    return ioopm_hash_table_size_lib (ht) == 0;
}

ioopm_list_t 
*ioopm_hash_table_keys_lib (const ioopm_hash_table_t *ht)
{
    ioopm_list_t *keys = ioopm_linked_list_create_lib (ht->eq_fun_key);

    if (!keys)
    {
        return NULL;
    }

    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            ioopm_linked_list_append_lib (keys, current_entry->key);
            current_entry = current_entry->next;
        }
    }
    return keys;
}

ioopm_list_t 
*ioopm_hash_table_values_lib (const ioopm_hash_table_t *ht)
{
    ioopm_list_t *values = ioopm_linked_list_create_lib(ht->eq_fun_value);
    if (!values)
    {
        return NULL;
    }

    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            ioopm_linked_list_append_lib(values, current_entry->value);
            current_entry = current_entry->next;
        }
    }
    return values;
}

bool 
ioopm_hash_table_has_key_lib (const ioopm_hash_table_t *ht, elem_t key)
{
    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            if (ht->eq_fun_key(current_entry->key, key))
            {
                return true;
            }
            current_entry = current_entry->next;
        }
    }
    return false;
}

bool 
ioopm_hash_table_has_value_lib (const ioopm_hash_table_t *ht, elem_t value, ioopm_eq_function *fun)
{
    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            if (fun(current_entry->value, value))
            {
                return true;
            }
            current_entry = current_entry->next;
        }
    }
    return false;
}

bool 
ioopm_hash_table_all_lib (const ioopm_hash_table_t *ht, ioopm_predicate *pred, void *arg)
{
    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            if (!(pred(current_entry->key, current_entry->value, arg)))
            {
                return false;
            }
            current_entry = current_entry->next;
        }
    }
    return true;
}

bool 
ioopm_hash_table_any_lib (const ioopm_hash_table_t *ht, ioopm_predicate *pred, void *arg)
{
    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            if (pred(current_entry->key, current_entry->value, arg))
            {
                return true;
            }
            current_entry = current_entry->next;
        }
    }
    return false;
}

void 
ioopm_hash_table_apply_to_all_lib (ioopm_hash_table_t *ht, ioopm_apply_function *apply_fun, void *arg)
{
    for (size_t i = 0; i < ht->primes[ht->index]; i++)
    {
        entry_t *current_entry = ht->buckets[i];
        while (current_entry != NULL)
        {
            apply_fun(current_entry->key, &current_entry->value, arg);
            current_entry = current_entry->next;
        }
    }
}