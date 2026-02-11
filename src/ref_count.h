#pragma once
#include <stdio.h>
#include <stdbool.h>

/**
 * @file ref_count.h
 * @author Ella Servin, Emil Nordin, Hannes Höglund, Hayk Davtyan, Teodora Rackov, Tyra Ysberg
 * @date 9 january 2026
 * @brief Reference-counted memory management interface.
 *
 * Provides functions to create, track, retain, and release memory-managed objects.
 * Supports arrays, individual objects, and automatic cleanup of objects with zero references.
 */

typedef void obj;
typedef struct ref_count ref_count_t;
typedef void (*function1_t)(obj *, ref_count_t *);
typedef struct obj_info obj_info_t;

/// @brief creates a ref_count_t struct
/// @return the new ref_count_t struct
ref_count_t *
ref_count_create();

bool 
ref_contains(obj *obj, ref_count_t *rfc);

/// @brief destroys a ref_count_t
/// @param rfc the main reference count object to be destroy
void 
ref_count_destroy(ref_count_t *rfc);

/// @brief increments the reference count of an object.
/// @param obj pointer to the object whose reference count should be increased.
/// @param rfc the main reference count object
/// @return true if successfull and false if not
/// If obj is NULL, the call is ignored.
bool 
retain(obj *obj, ref_count_t *rfc);

/// @brief decreases the reference count of an object.
/// @param obj pointer to the object whose reference count should be decremented.
/// @param rfc the main refrence count object
/// @return true if successfull and false if not
/// If the reference count reaches one, the object should be freed.
bool 
release(obj *obj, ref_count_t *rfc);

/// @brief returns the current reference count of an object.
/// @param obj pointer to the object whose reference count should be queried.
/// @param rfc the main refrence count object
/// @return the current object reference count.
size_t
rc(obj *obj, ref_count_t *rfc);

/// @brief allocate a new object with a reference count of 0, responsible for inserting pointer to hashtable.
/// @param bytes amount of bytes to allocate.
/// @param destructor function to use as a free on objects.
/// @param rfc the main refrence count object
/// @return NULL if memory runs out or the pointer to allocated object.
obj 
*allocate(size_t bytes, function1_t destructor, ref_count_t *rfc);

/// @brief allocates a array iof new objects with a reference count of 0.
/// @param elements the length of the array.
/// @param elem_size amount of bytes to allocate.
/// @param rfc the main refrence count object
/// @param destructor function to use as a free on objects.
/// @return NULL if memory runs out or the pointer to the first element in the array.
obj 
*allocate_array(size_t elements, size_t elem_size, function1_t destructor, ref_count_t *rfc);

void 
default_destructor(obj *obj, ref_count_t *rfc);

/// @brief frees an object.  
/// @param obj pointer to the object to be deallocated
/// @param rfc the main refrence count object
/// @return true if successfull and false if not
bool 
deallocate(obj *obj, ref_count_t *rfc);

/// @brief Checks if an object is tracked by the reference counter.
/// @param obj pointer to the object to be deallocated
/// @param rfc the main refrence count object
/// @return true if object is tracked, false otherwise.
bool 
ref_contains(obj *obj, ref_count_t *rfc);

/// @brief sets the limit on consecutive frees
/// @param limit the limit to set
/// @param rfc the main refrence count object
void 
set_cascade_limit(size_t limit, ref_count_t *rfc);

/// @brief gets the current cascade limit
/// @param rfc the main refrence count object
/// @return the current cascade limit
size_t
get_cascade_limit(ref_count_t *rfc);

/// @brief cleans up all objects with a reference count of zero, regardless of cascade limit.
/// @param rfc the main refrence count object
void 
cleanup(ref_count_t *rfc);

/// @brief cleans up all objects.
/// @param rfc the main refrence count object
void 
shutdown(ref_count_t *rfc);