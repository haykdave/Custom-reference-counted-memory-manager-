#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * @file common_lib.h
 * @author Ella Servin, Emil Nordin, Hannes Höglund, Hayk Davtyan, Teodora Rackov, Tyra Ysberg
 * Originally written by Ella Servin, Hjalmar Boström and later extended and documented
 * by the project group.
 * @date 9 january 2026
 * @brief Core data structures and types for lists and hash tables.
 *
 * Defines unions, structs, and type aliases used for linked lists, hash tables,
 * iterators, and generic elements. Provides basic functions and macros for
 * creating and comparing elements.
 */

#define int_elem(x) \
    (elem_t) { .i = (x) }
#define ptr_elem(x) \
    (elem_t) { .p = (x) }

typedef union elem elem_t;
typedef struct list ioopm_list_t;
typedef struct link link_t;
typedef struct entry entry_t;
typedef struct hash_table ioopm_hash_table_t;
typedef struct iterator ioopm_list_iterator_t;

typedef bool (ioopm_predicate) (elem_t key, elem_t value, void *extra);
typedef void (ioopm_apply_function) (elem_t key, elem_t *value, void *extra);
typedef bool ioopm_eq_function (elem_t a, elem_t b);
typedef size_t ioopm_hash_function (elem_t key);

// Equality and hash function prototypes in lib/common.c

/// @brief compares two integers to check if they are equal
/// @param a first element
/// @param b second element
/// @return true if the integer values are equal
bool 
int_eq_lib (elem_t a, elem_t b);

/// @brief compares two unsigned integers to check if they are equal
/// @param a first element
/// @param b second element
/// @return true if the values are equal
bool 
u_int_eq_lib (elem_t a, elem_t b);

/// @brief compares two boolean to check if they are equal
/// @param a first element
/// @param b second element
/// @return true if the boolean values are equal
bool 
bool_eq_lib (elem_t a, elem_t b);

/// @brief compares two floating point numbers to check if they are approximatly equal
/// @param a first element
/// @param b second element
/// @return true if the difference between the first and second element is less than EPSILON
bool 
float_eq_lib (elem_t a, elem_t b);

/// @brief compares two strings to check if they are equal
/// @param a first element
/// @param b second element
/// @return true if both strings are non-NULL and are identical, otherwise false
bool 
str_eq_lib (elem_t a, elem_t b);

/// @brief compares two pointers to check if they are equal
/// @param a first element
/// @param b second element
/// @return true if both strings are non-NULL and point to the same memory address, otherwise false
bool 
ptr_eq_lib (elem_t a, elem_t b);

/// @brief compares a hash value for a string
/// @param key containing the string to hash
/// @return a hash value for the given string
size_t 
str_hash_lib (elem_t key);

union elem
{
    int i;
    size_t ui;
    float f;
    bool b;
    char *s;
    void *p;
};

struct link
{
    elem_t element;
    struct link *next;
};

link_t *link_create_lib(elem_t element, link_t *next);

struct list
{
    struct link *first; /* dummy head */
    struct link *last;
    ioopm_eq_function *function;
    size_t size;
};

struct entry
{
    elem_t key;    // holds the key
    elem_t value;  // holds the value
    entry_t *next; // points to the next entry (possibly NULL)
};

struct hash_table
{
    size_t size;
    size_t load_cap;
    size_t index;
    ioopm_hash_function *hash_fun;
    ioopm_eq_function *eq_fun_key;
    ioopm_eq_function *eq_fun_value;
    entry_t **buckets;
    size_t primes[11];
};

struct iterator
{
    link_t *current;
    ioopm_list_t *list;
};