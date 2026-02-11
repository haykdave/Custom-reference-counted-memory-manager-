#include "ref_count.h"
#include "lib/lib.h"

/* Forward-declare a few destructor functions used only to prioritise
    container-like objects during shutdown. These are declared extern here
    to avoid including the demo header from the core `src` code. */

struct ref_count
{
    ioopm_hash_table_t *ht;
    size_t cascade_limit;
    ioopm_list_t *lst;
};

struct obj_info
{
    size_t rc;
    size_t size;
    function1_t destructor;
};

ref_count_t 
*ref_count_create()
{
    ref_count_t *new_obj = calloc(1, sizeof(ref_count_t));
    set_cascade_limit(100, new_obj);

    new_obj->ht = ioopm_hash_table_create_lib(NULL, ptr_eq_lib, ptr_eq_lib);
    new_obj->lst = ioopm_linked_list_create_lib(ptr_eq_lib);
    return new_obj;
}

bool 
ref_contains(obj *obj, ref_count_t *rfc)
{
    return ioopm_hash_table_has_key_lib(rfc->ht, ptr_elem(obj));
}

void 
ref_count_destroy(ref_count_t *rfc)
{
    /* Ensure all tracked objects are deallocated before destroying
       the internal bookkeeping structures. This runs container
       destructors and frees any remaining allocations. */
    shutdown(rfc);
    ioopm_hash_table_destroy_lib(rfc->ht);
    ioopm_linked_list_destroy_lib(rfc->lst);
    free(rfc);
}

bool 
retain(obj *obj, ref_count_t *rfc)
{
    bool success;
    elem_t element = ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(obj), &success);
    obj_info_t *obj_info = element.p;
    // TODO: Add a max ceiling for total refrences to an object
    if (!success)
    {
        return false;
    }
    obj_info->rc++;
    // ioopm_hash_table_insert_lib(rfc->ht, ptr_elem(obj), ptr_elem(obj_info));
    return true;
}

bool 
release(obj *obj, ref_count_t *rfc)
{
    bool success;
    elem_t element = ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(obj), &success);
    obj_info_t *obj_info = element.p;
    if (!success || obj_info->rc == 0)
    {
        return false;
    }

    obj_info->rc--;
    if (obj_info->rc == 0)
    {
        deallocate(obj, rfc);
        return true;
    }
    // ioopm_hash_table_insert_lib(rfc->ht, ptr_elem(obj), ptr_elem(obj_info));
    return false;
}

size_t
rc(obj *obj, ref_count_t *rfc)
{
    bool success;
    elem_t element = ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(obj), &success);
    obj_info_t *obj_info = element.p;
    if (success)
    {
        return obj_info->rc;
    }
    return 0;
}

obj 
*allocate(size_t bytes, function1_t destructor, ref_count_t *rfc)
{
    obj *obj = calloc(1, bytes);

    obj_info_t *obj_info = calloc(1, sizeof(obj_info_t));
    obj_info->rc = 0;
    obj_info->size = bytes;
    obj_info->destructor = destructor;

    ioopm_hash_table_insert_lib(rfc->ht, ptr_elem(obj), ptr_elem(obj_info));

    return obj;
}

obj 
*allocate_array(size_t elements, size_t elem_size, function1_t destructor, ref_count_t *rfc)
{
    obj *obj = calloc(elements, elem_size);

    obj_info_t *obj_info = calloc(1, sizeof(obj_info_t));
    obj_info->rc = 0;
    obj_info->size = elem_size * elements;
    obj_info->destructor = destructor;

    ioopm_hash_table_insert_lib(rfc->ht, ptr_elem(obj), ptr_elem(obj_info));

    return obj;
}

void 
default_destructor(obj *obj, ref_count_t *rfc)
{
    bool success;
    elem_t element = ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(obj), &success);
    if (!success)
    {
        return;
    }

    obj_info_t *info = element.p;
    size_t size = info->size;

    for (size_t i = 0; i + sizeof(void *) <= size; i += sizeof(void *))
    {
        void **ptr_loc = (void **)((char *)obj + i);
        void *ptr = *ptr_loc;

        if (ptr && ref_contains(ptr, rfc))
        {
            release(ptr, rfc);
        }
    }
}

bool 
deallocate(obj *obj, ref_count_t *rfc)
{
    bool success;
    elem_t element = ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(obj), &success);
    obj_info_t *obj_info = element.p;

    if (!success || ioopm_hash_table_has_key_lib(rfc->ht, ptr_elem(obj)) == false)
    {
        return false;
    }

    /* Call the object's destructor first. The destructor may access
       internal structures of the object; running it before removing the
       ref-count mapping reduces the risk that we free data the destructor
       still needs. After the destructor returns we remove the mapping and
       free the stored obj_info. */

    if (obj_info->destructor)
    {
        obj_info->destructor(obj, rfc);
    }
    else
    {
        default_destructor(obj, rfc);
    }

    /* Remove mapping from ref-count table now that destructor finished. */
    ioopm_hash_table_remove_lib(rfc->ht, ptr_elem(obj), NULL);

    free(obj);
    free(obj_info);

    return true;
}

void 
set_cascade_limit(size_t limit, ref_count_t *rfc)
{
    rfc->cascade_limit = limit;
}

size_t get_cascade_limit(ref_count_t *rfc)
{
    return rfc->cascade_limit;
}

static void 
filter_func(elem_t key, elem_t *value, void *lst)
{
    obj_info_t *obj_info = value->p;
    ioopm_list_t *list = (ioopm_list_t *)lst;

    if (obj_info->rc == 0)
    {
        ioopm_linked_list_append_lib(list, key);
    }
}

void 
cleanup(ref_count_t *rfc)
{
    if (ioopm_hash_table_is_empty_lib(rfc->ht))
    {
        return;
    }
    // ioopm_list_t *lst =  ioopm_linked_list_create_lib(ptr_eq_lib);

    // ioopm_hash_table_apply_to_all_lib(rfc->ht, filter_func, lst);

    ioopm_list_t *lst = ioopm_hash_table_keys_lib(rfc->ht);

    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(lst);
    elem_t value;

    while (ioopm_iterator_next_lib(iter, &value))
    {
        bool success;
        ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(value.p), &success);

        if (success)
        {
            // obj_info_t *obj_info = element.p;
            deallocate(value.p, rfc);
        }
    }
    ioopm_iterator_destroy_lib(iter);
    ioopm_linked_list_destroy_lib(lst);
}

static void 
filter_to_destroy(elem_t key, elem_t *value, void *lst)
{
    // obj_info_t *obj_info = value->p;
    //  todo: klagar på unused variable, pls fix
    (void)value;
    ioopm_list_t *list = (ioopm_list_t *)lst;

    ioopm_linked_list_append_lib(list, key);
}

// gets all keys(pointers to objects) and free them, no need to use relese or check rc since they are going to be freed anyway
void 
shutdown(ref_count_t *rfc)
{
    if (ioopm_hash_table_is_empty_lib(rfc->ht))
    {
        return;
    }
    ioopm_list_t *lst = ioopm_hash_table_keys_lib(rfc->ht);
    if (!lst)
    {
        return;
    }

    /* First pass: deallocate container-like objects so their destructors
       run while their internal structures are still intact. */
    ioopm_list_iterator_t *iter = ioopm_list_iterator_lib(lst);
    elem_t value;

    while (ioopm_iterator_next_lib(iter, &value))
    {
        bool success;
        elem_t element = ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(value.p), &success);
        if (!success)
        {
            continue;
        }
        obj_info_t *info = element.p;
    }
    ioopm_iterator_destroy_lib(iter);

    /* Second pass: deallocate any remaining objects. */
    ioopm_list_t *lst2 = ioopm_hash_table_keys_lib(rfc->ht);
    if (!lst2)
    {
        ioopm_linked_list_destroy_lib(lst);
        return;
    }
    ioopm_list_iterator_t *iter2 = ioopm_list_iterator_lib(lst2);

    while (ioopm_iterator_next_lib(iter2, &value))
    {
        bool success;
        (void)ioopm_hash_table_lookup_lib(rfc->ht, ptr_elem(value.p), &success);
        if (success)
        {
            deallocate(value.p, rfc);
        }
    }
    ioopm_iterator_destroy_lib(iter2);

    ioopm_linked_list_destroy_lib(lst);
    ioopm_linked_list_destroy_lib(lst2);
}