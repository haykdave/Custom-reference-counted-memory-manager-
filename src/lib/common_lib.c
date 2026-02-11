#include "common_lib.h"
#include <string.h>
#include <math.h>
#include <assert.h>

#define EPSILON 0.0001f

bool 
int_eq_lib (elem_t a, elem_t b)
{
    return a.i == b.i;
}

bool 
u_int_eq_lib (elem_t a, elem_t b)
{
    return a.ui == b.ui;
}

bool 
bool_eq_lib (elem_t a, elem_t b)
{
    return a.b == b.b;
}

bool 
float_eq_lib (elem_t a, elem_t b)
{
    return fabs (a.f - b.f) < EPSILON;
}

bool 
str_eq_lib (elem_t a, elem_t b)
{
    if (!a.s || !b.s)
    {
        return false;
    }

    return (strcmp(a.s, b.s) == 0);
}

bool 
ptr_eq_lib (elem_t a, elem_t b)
{
    if (!a.p || !b.p)
    {
        return false;
    }

    return a.p == b.p;
}

size_t 
str_hash_lib (elem_t key)
{
    assert (key.s);

    char *str = key.s;
    int result = 0;
    while (*str != '\0')
    {
        result += 1; //(unsigned char)(*str);
        str++;
    }
    return result;
}