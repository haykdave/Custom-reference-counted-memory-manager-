#pragma once
#include <stdbool.h>

//types common for hash_table, linked_list and iterator
typedef union elem elem_t;
typedef struct link link_t;
typedef struct list ioopm_list_t;
typedef void ioopm_apply_function(int index, elem_t *value, void *extra); 

/// @brief compares two elements, if a = b ->return 0,
/// if a < b -> return a negative number, if a > b -> return a posetive number
typedef int ioopm_eq_function(elem_t a, elem_t b);


union elem
{
  int integer;
  char *string;
  unsigned int unsigned_integer;
  size_t t;
  bool boolean;
  float float_number;
  void *void_pointer;
};

struct link
{
elem_t value;
struct link *next;
};

struct list
{
link_t *sentinel;
link_t *last;
size_t size;
ioopm_eq_function *eq_function;
};