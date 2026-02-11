# Design Report

## Overview 

Managing memory in C can be tricky. The reference counter is a system for managing heap memory in C. It tracks how many parts of a program are using each object. A reference is a pointer to heap memory, called a reference pointer. Memory is freed automatically when the reference count reaches zero.

---

## Data Structures

The system relies on a few core data structures to manage memory safely and efficiently:

- Reference Counter ('ref_count_t')
    - Tracks how many references exist to each object and knows how to free them when needed.  
- Memory Space ('memory_space_t')
    - Manages heap memory, keeps track of used and free blocks, and reuses memory when possible.  

---

### Reference Counter ('ref_count_t')

The reference counter is the main object responsible for managing all memory tracked. by the system. It stores all information needed to handle references, allocation and deallocations. The object contains:

- A hash table that maps each tracked object pointer to its reference information, including: 
    - The current reference count
    - A destructor function to free the object when it is no longer used. 
- A 'size_t' cascade limit, which restricts how many objects can be freed during a single release call 
- A linked list of cascade points, which keeps track of where deallocation stopped if the cascade limit is reached. This allows the system to pause and continue deallocation later using cleanup or shutdown

The cascade limit is a limit on how many frees we can do during one release. If the limit is reached, a pointer to where we stopped is stored in the list of cascade points. If the list is empty, there are no saved cascade points.

--- 

### Memory Space ('memory_space_t')

The memory space subsystem is responsible for managing heap memory using memory blocks. It tracks all allocated blocks and can reuse blocks that have been freed. The object contains: 

- A list of memory blocks ('memory_block_t'), where each memory block represents a block of allocated heap memory. Each block can be: 
    - Taken: currently in use. 
    - Free: available for future allocations
- Total allocated memory, representing the sum of memory in all blocks 
- Garbage memory refers to memory blocks that are no longer in use but have not yet been returned to the operating system. These blocks can be reused for future allocations. 
- A threshold value that determines when garbage memory should be freed back to the system 

When a program requests memory, the memory space first checks for available blocks in the free list, the garbage memory. If a suitable block is not found, a new block is allocated from the system using malloc or calloc. By reusing previously freed blocks whenever possible, the subsystem reduces the overhead of repeated system-level memory allocations

--- 

## Memory Management Strategy 

All heap allocations must be performed through the provided 'allocate' or 'allocate_array' functions. These functions: 

- Allocate memory through the memory space subsystem. 
- Register the object in the reference counter with an initial reference count of zero. 
- Associate a destructor function with the object. 

Memory is never freed directly by the user. Instead, deallocation is triggered when the reference count of an object reaches zero. 

---

## Object Lifetime and Ownership 

The system defines clear rules for who owns an object and when it should be freed:

- A function that creates an object owns it. 
- If the object is returned, ownership passes to the caller. 
- If a function returns a pointer to memory owned by another object, the caller does not own it and must not free or retain it. 
- The 'retain' function is used when ownership of a heap object is shared between more owners. 
- The 'release' function is used when an owner no longer needs the object. 

When the reference reaches zero, the destructor is called and memory is freed or returned to the memory space. 

--- 

## Integration into a Program 

To intergrate the reference counter into an existing program: 

- Replace all direct calls to 'malloc' and 'calloc' with the library functions 'allocate' or 'allocate_array'. These require: 
    - the 'ref_count' object
    - A destructor function

- Provide a destructor for heap-allocated objects. A destructor is a function that frees or cleans up an object when it is no longer used. If the object does not require special cleanup, the system provides a 'default no-op destructor' which does nothing but can be called.

example of using a no-op destructor: 
```c
   ref_count_t *rfc = ref_count_create();
   int *value = allocate(sizeof(int), NULL, rfc); // NULL = default no-op destructor
```
- Use 'retain' and 'release' according to ownership rules. 

--- 

## Design Decisions

The following design decisions were made intentionally to make the system reliable, modular, and easy to understand:

- Explicit 'retain' 'release' functions. Memory ownership is explicit, which prevents accidental double frees or leaks. 
- Hash table–based tracking. Allows fast lookup of reference counts and destructors.  
- Separating memory management from reference counting, this improves modularity and testability.
- Cascade limiting prevents performance spikes from long deallocation chains.  
- GNU-inspired coding style. Ensures readable and consistent code.

---

## Limitations and Future Work

Some things the system cannot do yet:

- It cannot detect circular references, which may cause memory leaks.  
- It is not safe to use from multiple threads at the same time.  
- Reference counting operations are not atomic.

In the future, these could be improved, along with smarter memory cleanup.  
Even with these limitations, the system works as intended and provides a solid foundation for managing memory in C.