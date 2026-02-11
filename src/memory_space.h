#include <stdbool.h>
#include <stddef.h>

/**
 * @file memory_space.h
 * @author Ella Servin, Emil Nordin, Hannes Höglund, Hayk Davtyan, Teodora Rackov, Tyra Ysberg
 * @date 9 january 2026
 * @brief Memory management interface for allocating, tracking, and freeing memory blocks.
 *
 * Provides functions to create memory spaces, allocate and free memory,
 * track garbage memory, and manage memory blocks efficiently.
 */

typedef struct memory_space memory_space_t;
typedef struct memory_block memory_block_t;

/// @brief Creates a new memory space.
/// @param cascade_limit Limit on how many free() can be done when cleaning garbage.
/// @param threshold Threshold for when to clean garbage.
/// @return A new memory space.
memory_space_t *
create_new_memory_space(size_t cascade_limit, double threshold);

/// @brief Destroys a memory space and free() all allocated memory.
/// @param memory_space Memoryspace to destroy.
void 
destroy_memory_space(memory_space_t *memory_space);

/// @brief Returns the total amount of memory allocated in the memory space.
/// @param mem_space Memory space to get total memory from.
/// @return Total amount of memory allocated in the memory space.
size_t 
get_total_memory(memory_space_t *mem_space);

/// @brief Returns the size of a memory block in bytes.
/// @param mem_block The memory block.
/// @return Size of the memory block in bytes.
size_t 
get_block_size(memory_block_t *mem_block);

/// @brief Returnes the pointer to the memory allocated in the memory block.
/// @param mem_block The memory block.
void *
get_block_pointer(memory_block_t *mem_block);

/// @brief Returns the amount of garbage memory in the memory space, (should be reused when posible).
/// @param mem_space Memory space to get garbage from.
/// @return Amount of garbage memory in the memory space.
size_t 
get_garbage(memory_space_t *mem_space);

/// @brief Returns the threshold for when to free memory.
/// @param mem_space Memory space to get threshold from.
/// @return Threshold for when to free memory.
double 
get_threshold(memory_space_t *mem_space);

/// @brief when memory is allocated we first need to check if we have any available memory in the linked list of memory blocks.
/// if we have available memory, we can return a pointer to that memory and set the corresponding memory block to empty.
/// if we do not have it, we use malloc/calloc to allocate more memory and create a new memory block.
/// @param mem_space memory space that keeps track of memory.
/// @param bytes how manny bytes to allocate space for.
/// @return Pointer to the allocated memory.
void *
memory_allocate(memory_space_t *mem_space, size_t bytes);

/// @brief if memory is no longer useful (aka garbage), we want to free it. Set the corresponding memory block to not taken.
/// we check how much garbage we have. If we have reached the threshold for
/// freeing memory, we can free some memory.
/// @param mem_space memory space that keeps track of memory.
/// @param mem_ptr what memory should be freed.
void 
memory_free(memory_space_t * mem_space, void *mem_ptr);

/// @brief checks if we should free memory with free()
/// @param mem_space memory space that keeps track of memory.
/// @return true if we should free memory, else false.
bool 
time_to_free(memory_space_t *mem_space);

/// @brief Looks for available memory in the list of memory blocks.
/// @param bytes how much memory we are looking fore.
/// @param mem_space memory space that keeps track of memory.
/// @return A memory block with at least bytes amount of memory, can also return null if it failes.
memory_block_t *
find_available_memory(size_t bytes, memory_space_t *mem_space);

/// @brief creates a new memory block and allocates memory for the memory block. Uses malloc/calloc under the hood.
/// @param bytes how much memory we are looking fore.
/// @param mem_space memory space that keeps track of memory.
/// @return a new memory block that is allredy put in the list of blocks. Can return NULL if it fails.
memory_block_t *
create_new_memory_block(size_t bytes, memory_space_t *mem_space);

/// @brief Check if a memory block is taken or not.
/// @param mem_block Memory block to check.
/// @return True if memory block is taken, else false.
bool 
mem_block_is_taken(memory_block_t *mem_block);

/// @brief Destroys a memory block. Does not remove it from list of memory blocks.
/// @param mem_block Block to destroy.
void 
destroy_memory_block(memory_block_t *mem_block);

/// @brief looks for a memory block with start == mem_ptr, returns the memory block, else throw assert since it should not happen
/// @param mem_space memory space that keeps track of memory.
/// @param mem_ptr memory pointer we are looking fore.
/// @return a memory block.
memory_block_t *
get_memory_block(memory_space_t * mem_space, void *mem_ptr);

/// @brief free memory until threshold is reached,  cascade limit is reached or all garbage is freed. Should search through memory 
//blocks for memory that is not taken. It should free all memory allocated in create_new_memory_block for all blocks.
/// @param mem_space memory space that keeps track of memory.
void 
free_garbage(memory_space_t *mem_space);
