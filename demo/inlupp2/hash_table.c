#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "hash_table.h"
#include "linked_list.h"
#include <assert.h>

#define No_Buckets 17
#define int_elem(x) (elem_t) { .integer=(x) }
#define ptr_elem(x) (elem_t) { .void_pointer=(x) }
#define string_elem(x) (elem_t) { .string=(x) }
#define ioopm_int_str_ht_insert(ht, i, s) \
   ioopm_hash_table_insert(ht, int_elem(i), ptr_elem(s))

struct entry
{
  elem_t key;     
  elem_t value;   
  entry_t *next; 
};

struct hash_table
{
  entry_t buckets[No_Buckets];
  size_t number_of_entries;
  ioopm_hash_function *hash_func;
  ioopm_eq_function *val_eq_function;
  ioopm_eq_function *key_eq_function;
  size_t number_of_buckets;
};

static entry_t *entry_create(elem_t key, elem_t val , entry_t *next) {
    entry_t *entry = malloc(sizeof(entry_t));
    entry->key = key;
    entry->value = val;
    entry->next = next;
    return entry;
}

ioopm_hash_table_t *ioopm_hash_table_create(ioopm_hash_function *hash_func, ioopm_eq_function *val_eq_function, ioopm_eq_function *key_eq_function)
{
  ioopm_hash_table_t *result = calloc(1, sizeof(ioopm_hash_table_t));

  result->number_of_entries = 0;
  result->hash_func = hash_func;
  result->key_eq_function = key_eq_function;
  result->val_eq_function = val_eq_function;
  return result;
}


//tar in en nod och tar bort alla noder i listan
static void entry_destroy(ioopm_hash_table_t *ht,entry_t *entry) {
  if(entry) {
    entry_t *temp = entry;
    entry = temp->next;
    ht->number_of_entries -= 1;
    free(temp);
    entry_destroy(ht, entry);
  }
}

void ioopm_hash_table_clear(ioopm_hash_table_t *ht) {
  // entry_t *buckets = ht->buckets;
  for(int i = 0; i < No_Buckets ; i++) {

    entry_t *sentinel = &ht->buckets[i];
    entry_t *current_entry = sentinel->next;
    sentinel->next = NULL;
    entry_destroy(ht, current_entry);
  }
  ht->number_of_entries = 0;
}

void ioopm_hash_table_destroy(ioopm_hash_table_t *ht) {
  ioopm_hash_table_clear(ht);
  free(ht);
}

size_t ioopm_hash_table_size(ioopm_hash_table_t *ht) {
    return ht->number_of_entries;
}

bool ioopm_hash_table_is_empty(ioopm_hash_table_t *ht) {
  if(ht->number_of_entries == 0) {
    return true;
  }else{
    return false;
  }
}


static entry_t *find_previous_entry_for_key(entry_t *entry, elem_t key, ioopm_hash_table_t *ht) {
  ioopm_eq_function *compare_key = ht->key_eq_function;
  if(entry->next == NULL) {
    return entry;
  }
  entry_t *previous = entry;
  entry_t *current = entry->next;
    while(current != NULL &&  compare_key(current->key, key) < 0) { //(current != NULL &&  compare_key(current->key, key) < 0) 
        previous = current;
        current = current->next;
    }
    return previous;
}

void ioopm_hash_table_insert(ioopm_hash_table_t *ht, elem_t key, elem_t value)
{
  ioopm_hash_function *hash_func = ht->hash_func;
  int bucket = hash_func(key);
  entry_t *entry = find_previous_entry_for_key(&ht->buckets[bucket], key, ht);
  entry_t *next = entry->next;

  ioopm_eq_function *key_is_equal = ht->key_eq_function;

  if (next != NULL && key_is_equal(next->key, key) == 0)
    {
      next->value = value;
    }else
    {
      entry->next = entry_create(key, value, next);
      ht->number_of_entries = ht->number_of_entries + 1;
    }
}

bool ioopm_hash_table_lookup(ioopm_hash_table_t *ht, elem_t key, elem_t *result){
  ioopm_hash_function *hash_func = ht->hash_func;
  int bucket = hash_func(key);

  entry_t *bucket_to_check = &ht->buckets[bucket];
  entry_t *temp = find_previous_entry_for_key(bucket_to_check, key, ht);
  entry_t *next = temp->next;

  ioopm_eq_function *key_is_equal = ht->key_eq_function;
  if (next && key_is_equal(next->key, key) == 0){
    *result = next->value;
    return true;
  }else{
    return false;
  }
}

bool ioopm_hash_table_remove(ioopm_hash_table_t *ht, elem_t key, elem_t *removed_item) {
  ioopm_hash_function *hash_func = ht->hash_func;
  int bucket = hash_func(key);

  entry_t *bucket_to_check = &ht->buckets[bucket];
  entry_t *temp = find_previous_entry_for_key(bucket_to_check, key, ht);
  entry_t *next = temp->next;

  ioopm_eq_function *key_is_equal = *(ht->key_eq_function);

  if (next && key_is_equal(next->key, key) == 0){
    temp->next = next->next;
    *removed_item = next->value;
    free(next);
    ht->number_of_entries -= 1;
    return true;
  }else{
    return false;
  }
}


ioopm_list_t *ioopm_hash_table_keys(ioopm_hash_table_t *ht) {

  ioopm_list_t *keys_linked_list = ioopm_linked_list_create(ht->key_eq_function);

 int count = 0;
 for(int bucket = 0; bucket < No_Buckets; bucket++) {
    entry_t *sentinel = &ht->buckets[bucket];
    entry_t *current_entry = sentinel->next;

    while(current_entry) {
  ioopm_linked_list_append(keys_linked_list, current_entry->key);
       count += 1;
       current_entry = current_entry->next;
    }
   }
  return keys_linked_list;
}

ioopm_list_t *ioopm_hash_table_values(ioopm_hash_table_t *ht) {

  ioopm_list_t *value_linked_list = ioopm_linked_list_create(ht->val_eq_function);

 int count = 0;
 for(int bucket = 0; bucket < No_Buckets; bucket++) {
    entry_t *sentinel = &ht->buckets[bucket];
    entry_t *current_entry = sentinel->next;

    while(current_entry) {
       ioopm_linked_list_append(value_linked_list, current_entry->value);
       count += 1;
       current_entry = current_entry->next;
    }
   }
  return value_linked_list;
}

char *ioopm_strdup(char *str)
{
  size_t len = strlen(str);
  char *result = calloc(len + 1, sizeof(char));
  strncpy(result, str, len);
  return result;
}

static bool key_equiv(elem_t key, elem_t value_ignored, void *x, ioopm_hash_table_t *ht)
{
  ioopm_eq_function *is_same_key = ht->key_eq_function;
  (void) value_ignored;
  elem_t *other_key_ptr = x;
  elem_t other_key = *other_key_ptr;
  return is_same_key(key, other_key) == 0;
}

static bool val_equiv(elem_t key_ignored, elem_t value, void *x, ioopm_hash_table_t *ht)
{
  (void) key_ignored;
  ioopm_eq_function *value_is_same = ht->val_eq_function;
  elem_t other_value = *(elem_t *)x;

  return value_is_same(value, other_value) == 0;
}

bool ioopm_hash_table_has_key(ioopm_hash_table_t *ht, elem_t key) {
  return ioopm_hash_table_any(ht, &key_equiv, &key); 
}

bool ioopm_hash_table_has_value(ioopm_hash_table_t *ht, elem_t *value) {
  return ioopm_hash_table_any(ht, &val_equiv, value); 
}

bool ioopm_hash_table_all(ioopm_hash_table_t *ht, ioopm_ht_predicate *pred, void *arg) {
  size_t ht_size = ioopm_hash_table_size(ht);

  ioopm_list_t *keys = ioopm_hash_table_keys(ht);
  ioopm_list_t *values = ioopm_hash_table_values(ht);

  elem_t *key_storage = calloc(1, sizeof(elem_t));
  elem_t *value_storage = calloc(1, sizeof(elem_t));
  for(size_t i = 0; i < ht_size; i++) {
      bool key_sucess = ioopm_linked_list_get(keys, i, &key_storage);
      bool value_sucess = ioopm_linked_list_get(values, i, &value_storage);
      assert(key_sucess && value_sucess && " all not sucessfull!");

      if(key_sucess && value_sucess) {
        if(pred(*key_storage, *value_storage, arg, ht) == false) {
        ioopm_linked_list_destroy(keys);
        ioopm_linked_list_destroy(values);

        free(key_storage);
        free(value_storage);
        return false;
      }
      }else{
        ioopm_linked_list_destroy(keys);
        ioopm_linked_list_destroy(values);
        free(key_storage);
        free(value_storage);
        return true;
      }


    }
  ioopm_linked_list_destroy(keys);
  ioopm_linked_list_destroy(values);
  free(key_storage);
  free(value_storage);
  return true;
}

bool ioopm_hash_table_any(ioopm_hash_table_t *ht, ioopm_ht_predicate *pred, void *arg) {
  size_t ht_size = ioopm_hash_table_size(ht);

  ioopm_list_t *keys = ioopm_hash_table_keys(ht);
  ioopm_list_t *values = ioopm_hash_table_values(ht);

  elem_t *value_storage = calloc(1, sizeof(elem_t));
  elem_t *key_storage = calloc(1, sizeof(elem_t));

  for(size_t i = 0; i < ht_size; i++) {
    bool value_sucess = ioopm_linked_list_get(values, i, &value_storage);
    bool key_sucess = ioopm_linked_list_get(keys, i, &key_storage);

    if(value_sucess && key_sucess) {
      if(pred(*key_storage, *value_storage, arg, ht) == true) {
        ioopm_linked_list_destroy(keys);
        ioopm_linked_list_destroy(values);

        free(key_storage);
        free(value_storage);
        return true;
      }
    }else{
      ioopm_linked_list_destroy(keys);
      ioopm_linked_list_destroy(values);
      free(key_storage);
      free(value_storage);
  return false;
    }
      
    }
  ioopm_linked_list_destroy(keys);
  ioopm_linked_list_destroy(values);
  free(key_storage);
  free(value_storage);
  return false;
}

void ioopm_hash_table_apply_to_all(ioopm_hash_table_t *ht, ioopm_ht_apply_function *apply_fun, void *arg) {
  for(int i = 0; i < No_Buckets; i++) {
    entry_t *sentinel = &ht->buckets[i];
    entry_t *current_entry = sentinel->next;

    while(current_entry) {
      elem_t *value = &current_entry->value;
      apply_fun(current_entry->key, value, arg); 
      current_entry = current_entry->next;
    }
  }
}

size_t ioopm_hash_int_func(elem_t key) {
  return key.integer % No_Buckets;
}

size_t ioopm_string_hash(elem_t key)
{
  char *key_str = key.string;
  size_t result = 0;
  do
    {
      result += *key_str;
    }
  while (*++key_str != '\0');
  return result % No_Buckets;
}

int ioopm_int_eq_func(elem_t value_a, elem_t value_b) {
  if(value_a.integer == value_b.integer) {
    return 0;
  }else if(value_a.integer < value_b.integer){
    return -1;
  }else{
    return 1;
  }
}

int ioopm_ptr_eq_func(elem_t value_a, elem_t value_b) {
  if(value_a.void_pointer == value_b.void_pointer) {
    return 0;
  }else if(value_a.void_pointer < value_b.void_pointer){
    return -1;
  }else{
    return 1;
  }
}

int ioopm_size_t_eq_func(elem_t value_a, elem_t value_b) {
  if(value_a.t == value_b.t) {
    return 0;
  }else if(value_a.t < value_b.t){
    return -1;
  }else{
    return 1;
  }
}

int ioopm_string_eq_func(elem_t string1, elem_t string2) {
    return strcmp(string1.string, string2.string);
}

