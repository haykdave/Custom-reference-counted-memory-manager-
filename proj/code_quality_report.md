# Code Quality Report

## 1. Coding Standard and Consistency

### 1.1 Chosen Coding Standard
- **Coding standard used:** GNU coding standards
- **Motivation for choosing this standard:** The team had earlier experience with this coding standard, therefore it was the most comfortable choice. 

### 1.2 Ensuring Consistency

At the beginning of the project the team tried to follow the chosen style guide as much as possible. However, while the project was developing, more complex problems arose. The team agreed to temporarily prioritize functionality and problem solving instead of strictly following the style guide. Instead, following the style guide was postponed until closer to the end of the project, when someone went through the code to check that everything matched the GNU standard. Deviations from the standard were mainly handled when someone on the team was reviewing a pull request. 

Formatting was mainly handled using the C/C++ extension in Visual Studio Code, and the GNU coding standard was used as a guideline when formatting and reviewing the code.

### 1.3 Examples

- Example 1:

```c
void
database_destructor(obj *obj, ref_count_t *rfc)
{
    if (obj == NULL)
        return;

    db_t *db = obj;

    release (db->carts_list, rfc);
    release (db->merch_ht, rfc);
    release (db->shelf_ht, rfc);
}

```

- Example 2:

```C
bool
ref_contains (obj *obj, ref_count_t *rfc)
{
    return ioopm_hash_table_has_key_lib (rfc->ht, ptr_elem (obj));
}
```

- Example 3:  

```c
if (obj_info->rc == 0)
{
    deallocate (obj, rfc);
    return true;
}
```

---

## 2. Readability

### 2.1 Definition of Readability in the Project

Readable code in this project refers to more than just working in GNU coding standard. The code should have descriptive naming of functions, variables and files. It should also contain comments that explain why something is done, not what the code does. Lastly, functions should have limited length to improve overview and understanding.

### 2.2 Naming

Many functions, variables and files are named in a descriptive and self-explanatory way. However, some names, for example 'free_all' can seem a bit confusing for someone who has not been a part of the project development. This was mostly handled by relying on how the functions were used in the code and by adding descriptions in the header files.

The codebase uses both prefix and suffix to clarify ownership and functionality. Functions that belong to the reference counter module are named with the prefix ref_, while destructor functions are given the suffix _destructor. At the time of writing this report, there are no functions marked as static. However, the team discussed that some functions need to be changed to static at the end of the project while reviewing the codebase to ensure compliance with the coding standard.

### 2.3 Structure and Control Flow

To avoid so called "macho coding" the team kept control flow clear and easy to follow. Instead of compact one-liners or nested expressions, the code uses intermediate variables (such as success, element, obj_info) along with clear early returns. Destructors and deallocation logic are written step by step to make ownership and memory behavior easier to understand

There was no strict limit on function length, but the general idea was to keep functions focused on one main task and to split more complex solutions into helper functions. For example, reference count updates are handled in retain and release, while the actualy cleanup and freeing is handled in deallocate. In the same way, cleanup that depends on the object type is handled in separate destructor functions, making the code simpler to understand.

### 2.4 Comments and Documentation

Functions that are not self explanatory usually contain comments that explain what specific parts of the function do, rather than describing the behaviour of the entire function. In this way, comments are mainly used to explain complex components or less obvious logic. Public interfaces are documented with the use of Doxygen, where a function's purpose, parameters and return type are described in the header files.

Example: Comment in Cleanup

```c
// gets all keys (pointers to objects) and free them, no need to use release or check rc since they are going to be freed anyway
```

Example: Use of Doxygen

```c
/// @brief Creates a new memory space.
/// @param cascade_limit Limit on how many free() can be done when cleaning garbage.
/// @param threshold Threshold for when to clean garbage.
/// @return A new memory space.
memory_space_t *
create_new_memory_space(size_t cascade_limit, double threshold);
```

### 2.5 Consequences

These choices have made the code easier to read and understand by having a clear structure and an easy control flow to follow. The functions are divided so each part has an individual responsibility, which makes it easier to see what the code does without having to read everything in detail. By avoiding compact and "smart" code it becomes easier to review changes and eventually find errors. Comments are used to explain less obvious logic, which further helps both understanding and code reviews.

---

## 3. Maintainability

### 3.1 Modular Structure

Reference counting core (ref_count.c/.h)
Responsible for the reference counting API: creating/destroying the ref-count context, tracking objects in the hash table and providing allocate, allocate_array, retain, release, rc, and deallocate. It also handles cleanup/shutdown logic.

Destructor module (destructors.c/.h)
Contains type-specific destructor functions (e.g., hash_table_destructor, linked_list_destructor, database_destructor, etc.). Each destructor knows how to release the references inside its object type.

Reusable data structures
The project reuses data structures developed in Assignment 2, such as hash tables, linked lists, and iterators.

### 3.2 Module Interfaces

Internal details are kept private by placing implementation-specific data structures in the ".c" files instead of exposing them in header files. Other parts of the system interact with each module through the functions declared in the corresponding ".h" files without needing access to internal data.

Public and private functions are separated by only listing the public API in the header files. Helper functions that are only used within a module are kept in the ".c" file and are not meant to be used elsewhere. In some cases, these internal helper functions are marked as static to limit their visibility to the file where they are defined.

### 3.3 DRY (Don't repeat yourself) and Reuse

Duplicated logic was mainly identified during code reviews and when similar patterns appeared in multiple functions. When the same or very similar code needed to be used in several places it was broken into shared helper functions to avoid repetition and make the code easier to maintain.

Reuse was achieved by gathering common functionality into clear helper functions and modules. For example, allocation, deallocation, and reference counting logic are handled centrally in the reference counting module, while type-specific cleanup is placed in separate destructor functions. In this way, duplicated code is avoided and responsibilities are kept clearly separated.

### 3.4 Consequences

This design makes it easier to change and extend the system because each module has a clear responsibility. The reference counting module can be further developed without needing to change type-specific logic, since that logic is handled in separate destructor functions. When new data types are added it is often enough to implement a new destructor and connect it to the object, without modifying the core logic. This also makes debugging and testing easier as changes are more isolated and affect fewer parts of the system.

---

## 4. Correctness and Robustness

### 4.1 Preconditions and Error Handling

The system protects itself against invalid input by consistently checking input and state before logic is executed. In many functions, early returns are used to handle incorrect or unexpected cases, for example by checking if a pointer is NULL or if internal data structures are empty. In the reference counting module it is always checked whether an object is registered by performing a lookup in the hash table together with a success flag, and functions exit early if the object is not known by the system. This prevents operations from being performed on objects that are not tracked.

Error handling is pretty consistent within each module, though the approach depends on where you are in the code. In the reference counting core return values are often used to signal errors or invalid states, such as returning false or 0 when an operation cannot be executed. In the memory management part, assert is instead used to catch programming errors that are not expected to occur during correct usage of the system. Overall, this means that errors are handled clearly and early, even though the strategy differs slightly between modules.

### 4.2 Memory Correctness

To reduce memory leaks, double frees, and "use after free" bugs, memory management was handled through the reference counting API (allocate, retain, release and deallocate) instead of calling malloc/free directly in most places. The code in the project was regularly checked using Valgrind and many issues were found and fixed with the help of this tool. 

---

## 5. Testability

### 5.1 Design for Testability

The architecture makes the code easier to test by separating responsibilities into clear modules. The reference counting logic is kept separate from type-specific cleanup, which allows individual parts to be tested without needing the entire system. Functions are generally small and focused with clear inputs and return values. This makes them suitable for unit testing. Since most core functions return a value that indicates success or failure, the tests can easily verify correct behavior.

### 5.2 Unit Testing

The project uses CUnit as the unit testing framework. While the goal of the tests is that each test case should focus on testing one specific behavior or scenario, in most cases not every test checks exactly one behaviour. The tests are written with simple setups and focus on showing what functionality is being tested, which makes the results easier to understand and maintain.

Example:
```c
void
test_default_destructor_edge (void)
{
    ref_count_t *rfc = ref_count_create ();
    int *fruit = allocate (sizeof (int), int_destructor, rfc);
    retain (fruit, rfc);
    void **apple = allocate (sizeof (void *), NULL, rfc);
    *apple = fruit;
    deallocate (apple, rfc);
    CU_ASSERT_EQUAL (rc (fruit, rfc), 0);
    ref_count_destroy (rfc);
}
```

### 5.3 Integration and Regression Testing

The cooperation between modules is tested indirectly by unit tests and by running the system as a whole, for example through the demo code. Since the reference counting module works together with destructors and reused data structures from Assignment 2, these interactions are tested when functions such as allocate, retain, release and deallocate are used together. In this way, it is verified that the modules work correctly together even if they are tested separately.

Regression testing is done by rerunning existing tests after changes have been made to the code. When bugs are discovered and fixed, previously working tests are run again to make sure they still pass. This helps catch changes that accidentally reintroduce old bugs or create new issues even though regression tests are not separated from the existing unit and integration tests.

### 5.4 Coverage

Code and branch coverage is measured using the tool gcov. Some uncovered parts may still appear because the code contains checks that are very unlikely to be triggered in practice. For example:
```C
ioopm_list_t *lst = ioopm_hash_table_keys_lib (rfc->ht);
if (!lst)
{
    return;
}
```
In this case, the list will almost always be created successfully and will not be NULL. The check mainly exists as a safety measure, and the only realistic scenario where it would fail is if the system runs out of memory, which is very unlikely to happen during normal execution.

---

## 6. Performance

Performance has not been the only focus of the project. Instead, priority has been shared between correctness, clear structure and a stable foundation. At the same time, obviously inefficient solutions were avoided, for example by keeping functions simple and avoiding unnecessary calculations or repeated traversal of data structures. Parts of the system that are executed frequently, such as reference counting functions and destructors, are written in a clear and reasonably efficient way without unnecessary complexity.

---

## 7. GitHub

### 7.1 Use of Issue Tracking

Issues were usually created when memory related problems or other more complex issues appeared during development. When a teammate worked on fixing an issue a separate branch was created, typically named something like Bugfix/nameOfTheIssue/bug. Once the issue was resolved, a pull request was opened to merge the fix back into the dev branch.

### 7.2 Examples

- Issue #: 56 

  - Problem: When running webstore_main and choosing Add merchandise, the program crashes with a segmentation fault. Valgrind reports an invalid read originating from linked_list_destructur, specifically when dereferencing lst->sentinel->next.

  - Proposed fix: Add a defensive NULL-check in linked_list_destructur to safely handle lists without a sentinel node.

  - Result: The segmentation fault was resolved and the program no longer crashes in this scenario.
  
---

## 8. Self-Criticism and Improvement Potential

One thing that could be improved is overall consistency in the codebase. For example, error handling is handled slightly differently in different parts of the code; the reference counting core mostly uses return values, meanwhile the memory_space module relies more on assert. The team agrees that with more time the code could also be cleaned up by marking more helper functions as static and making naming a bit more consistent.

If the project continued an obvious next step would be to either further integrate the memory_space module or decide to remove it if it is not needed. The test suite could also be expanded, especially for edge cases and less common failure scenarios.

---