#include "memory_space.h"
#include "lib/lib.h"
#include <assert.h>
#include <string.h>

/*
     makes changes if ref_count to move some things to memory space within ref_count, makes the two parts more separate.
     they were not really used by ref_count yet anyway. Should look like:
     struct ref_count
     {
         ioopm_hash_table_t *ht;
         memory_space_obj
     };
     memory space keeps track of where we have allocated memory, what is garbage and if we can reuse it.
*/
struct memory_space
{
    ioopm_list_t *memory_blocks; /* a linked list of memory blocks (elem_t void ptr) */
    size_t cascade_limit;        /* replaces cascade limit in ref_count obj */
    size_t total_mem;            /* How much memory we have available in memory space, taken or garbage */
    size_t garbage;              /* How much of allocated memory is garbage */
    double threshold;            /* when to free memory with free(), for example if garbage / available_mem > x, we free memory, where x is threshold
                                                                    we should try different threshold to see when we use the least memory and have even use of free() */
};

/* a memory block represents some memory somewhere that we have allocated */
struct memory_block
{
    size_t size; /* how many bytes of memory the block has allocated */
    void *start; /* pointer to where memory is allocated */
    bool taken;  /* states if memory block is taken or not */
};


size_t
get_total_memory (memory_space_t *mem_space)
{
    return mem_space->total_mem;
}

size_t
get_garbage (memory_space_t *mem_space)
{
    return mem_space->garbage;
}

double
get_threshold (memory_space_t *mem_space)
{
    return mem_space->threshold;
}

size_t
get_block_size (memory_block_t *mem_block)
{
    return mem_block->size;
}

void *
get_block_pointer (memory_block_t *mem_block)
{
    return mem_block->start;
}

bool
mem_block_is_taken (memory_block_t *mem_block)
{
    return mem_block->taken;
}

/* removes all elements in list of memory blocks and frees the memory */
static void
free_all (memory_space_t *mem_space)
{
    if (ioopm_linked_list_is_empty_lib (mem_space->memory_blocks))
        {
            return;
        }
    ioopm_list_iterator_t *block_iter = ioopm_list_iterator_lib (mem_space->memory_blocks);
    do
        {
            elem_t block = ptr_elem (NULL);
            ioopm_iterator_next_lib (block_iter, &block);
            ioopm_iterator_remove_lib (block_iter, &block);
            memory_block_t *removed = block.p;
            destroy_memory_block (removed);
        }
    while (ioopm_iterator_has_next_lib (block_iter));
    ioopm_iterator_destroy_lib (block_iter);
}

memory_space_t *
create_new_memory_space (size_t cascade_limit, double threshold)
{
    memory_space_t *new_mem_space = calloc (1, sizeof (memory_space_t));
    new_mem_space->memory_blocks = ioopm_linked_list_create_lib (ptr_eq_lib);
    assert (new_mem_space || new_mem_space->memory_blocks); /* if this fails, program must shut down */
    new_mem_space->cascade_limit = cascade_limit;
    new_mem_space->total_mem = 0;
    new_mem_space->garbage = 0;
    new_mem_space->threshold = threshold;
    return new_mem_space;
}

void
destroy_memory_space (memory_space_t *mem_space)
{
    free_all (mem_space);
    assert (ioopm_linked_list_size_lib (mem_space->memory_blocks) == 0);
    ioopm_linked_list_destroy_lib (mem_space->memory_blocks);
    free (mem_space);
}

void *
memory_allocate (memory_space_t *mem_space, size_t bytes)
{
    if (mem_space->garbage >= bytes)
        {
            memory_block_t *mem_block = find_available_memory (bytes, mem_space);
            if (mem_block != NULL)
                {
                    memset (mem_block->start, 0, mem_block->size); /*Now initializes new memory as 0/null preventing bugs from old data*/
                    mem_block->taken = true;
                    mem_space->garbage -= bytes;
                    return mem_block->start;
                }
        }
    else
        {
            memory_block_t *new_mem_block = create_new_memory_block (bytes, mem_space);
            if (new_mem_block == NULL)
                {
                    return NULL;
                }
            else
                {
                    new_mem_block->taken = true;
                    mem_space->total_mem += bytes;
                    return new_mem_block->start;
                }
        }
    return NULL;
}

void
memory_free (memory_space_t *mem_space, void *mem_ptr)
{
    assert (mem_ptr != NULL);
    memory_block_t *mem_block = get_memory_block (mem_space, mem_ptr);
    assert (mem_block_is_taken (mem_block) == true);
    mem_block->taken = false;
    mem_space->garbage += mem_block->size;
    if (time_to_free (mem_space))
        {
            free_garbage (mem_space);
        }
}

bool
time_to_free (memory_space_t *mem_space)
{
    if (get_total_memory (mem_space) == 0 || get_garbage (mem_space) == 0)
        {
            return false;
        }
    else
        {
            return ((double) get_garbage (mem_space) / (double) get_total_memory (mem_space)) >= get_threshold (mem_space);
        }
}

memory_block_t *
find_available_memory (size_t bytes, memory_space_t *mem_space)
{
    if (ioopm_linked_list_is_empty_lib (mem_space->memory_blocks))
        {
            return NULL;
        }
    ioopm_list_iterator_t *block_iter = ioopm_list_iterator_lib (mem_space->memory_blocks);
    do
        {
            elem_t block = ptr_elem (NULL);
            ioopm_iterator_next_lib (block_iter, &block);
            memory_block_t *current_block = block.p;
            if (mem_block_is_taken (current_block) == false && current_block->size == bytes)
                {
                    ioopm_iterator_destroy_lib (block_iter);
                    return current_block;
                }
        }
    while (ioopm_iterator_has_next_lib (block_iter));
    ioopm_list_iterator_t *block_iter_2 = ioopm_list_iterator_lib (mem_space->memory_blocks);
    do
        {
            elem_t block = ptr_elem (NULL);
            ioopm_iterator_next_lib (block_iter_2, &block);
            memory_block_t *current_block = block.p;
            if (mem_block_is_taken (current_block) == false && current_block->size > bytes)
                {
                    ioopm_iterator_destroy_lib (block_iter_2);
                    ioopm_iterator_destroy_lib (block_iter);
                    return current_block;
                }
        }
    while (ioopm_iterator_has_next_lib (block_iter_2));
    ioopm_iterator_destroy_lib (block_iter_2);
    ioopm_iterator_destroy_lib (block_iter);
    return NULL;
}

memory_block_t *
create_new_memory_block (size_t bytes, memory_space_t *mem_space)
{
    memory_block_t *new_mem_block = calloc (1, sizeof (memory_block_t));
    new_mem_block->start = calloc (1, bytes);
    assert (new_mem_block || new_mem_block->start); /* if this fails, program must shut down */
    new_mem_block->taken = false;
    new_mem_block->size = bytes;
    ioopm_linked_list_append_lib (mem_space->memory_blocks, ptr_elem (new_mem_block));
    return new_mem_block;
}

void
destroy_memory_block (memory_block_t *mem_block)
{
    free (mem_block->start);
    free (mem_block);
}

memory_block_t *
get_memory_block (memory_space_t *mem_space, void *mem_ptr)
{
    if (ioopm_linked_list_is_empty_lib (mem_space->memory_blocks))
        {
            return NULL;
        }
    ioopm_list_iterator_t *block_iter = ioopm_list_iterator_lib (mem_space->memory_blocks);
    do
        {
            elem_t block = ptr_elem (NULL);
            ioopm_iterator_next_lib (block_iter, &block);
            memory_block_t *current_block = block.p;
            if (current_block->start == mem_ptr)
                {
                    ioopm_iterator_destroy_lib (block_iter);
                    return current_block;
                }
        }
    while (ioopm_iterator_has_next_lib (block_iter));
    ioopm_iterator_destroy_lib (block_iter);
    assert (false && "pointer not in mem_space");
    return NULL;
}

void
free_garbage (memory_space_t *mem_space)
{
    if (ioopm_linked_list_is_empty_lib (mem_space->memory_blocks))
        {
            return;
        }
    size_t cascade_count = 0;
    ioopm_list_iterator_t *block_iter = ioopm_list_iterator_lib (mem_space->memory_blocks);
    do
        {
            elem_t block = ptr_elem (NULL);
            ioopm_iterator_next_lib (block_iter, &block);
            memory_block_t *current_block = block.p;
            if (mem_block_is_taken (current_block) == false)
                {
                    ioopm_iterator_remove_lib (block_iter, &block);
                    memory_block_t *removed = block.p;
                    mem_space->garbage -= removed->size;
                    mem_space->total_mem -= removed->size;
                    destroy_memory_block (removed);
                    cascade_count++;
                }
        }
    while (time_to_free (mem_space)
                 && cascade_count < mem_space->cascade_limit
                 && ioopm_iterator_has_next_lib (block_iter));
    ioopm_iterator_destroy_lib (block_iter);
}
