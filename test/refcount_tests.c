#include <CUnit/Basic.h>
#include <stddef.h>
#include "../src/ref_count.h"
#include "../src/memory_space.h"
#include "../src/lib/lib.h"

int init_suite(void)
{
    return 0;
}

int clean_suite(void)
{
    return 0;
}

void int_destructor(obj *obj, ref_count_t *rfc)
{
    (void)rfc;
    if (obj == NULL)
    {
        return;
    }
    int *integer = obj;
    (void)integer;
}

// REFERENCE COUNT TESTS

void 
test_create_destroy()
{
    ref_count_t *rfc = ref_count_create();
    CU_ASSERT_PTR_NOT_NULL_FATAL(rfc);

    ref_count_destroy(rfc);
}

void 
test_allocate_and_rc()
{
    ref_count_t *rfc = ref_count_create();
    int *object = allocate(sizeof(int), int_destructor, rfc);

    CU_ASSERT_PTR_NOT_NULL(object);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    int test;
    CU_ASSERT_EQUAL(rc(&test, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_allocate_array()
{
    ref_count_t *rfc = ref_count_create();
    int *array = allocate_array(3, sizeof(int), int_destructor, rfc);
    CU_ASSERT_PTR_NOT_NULL(array);

    retain(array, rfc);
    CU_ASSERT_EQUAL(rc(array, rfc), 1);

    CU_ASSERT_PTR_NOT_NULL(array);

    release(array, rfc);
    CU_ASSERT_EQUAL(rc(array, rfc), 0);
    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_retain_release()
{
    ref_count_t *rfc = ref_count_create();
    int *object = allocate(sizeof(int), int_destructor, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    retain(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 1);

    retain(object, rfc);
    CU_ASSERT_FALSE(release(object, rfc));
    CU_ASSERT_EQUAL(rc(object, rfc), 1);

    CU_ASSERT_TRUE(release(object, rfc));
    CU_ASSERT_FALSE(retain(object, rfc));

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_already_zero_release()
{
    ref_count_t *rfc = ref_count_create();
    int *object = allocate(sizeof(int), int_destructor, rfc);

    CU_ASSERT_FALSE(release(object, rfc));
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    ref_count_destroy(rfc);
}

void 
test_deallocate_invalid()
{
    ref_count_t *rfc = ref_count_create();
    int invalid = 10;

    CU_ASSERT_FALSE(deallocate(&invalid, rfc));
    ref_count_destroy(rfc);
}

void 
test_deallocate_miss()
{
    ref_count_t *rfc = ref_count_create();
    int value = 5;

    CU_ASSERT_FALSE(deallocate(&value, rfc));
    ref_count_destroy(rfc);
}

void 
test_cascade_limit_basic()
{
    ref_count_t *rfc = ref_count_create();

    set_cascade_limit(5, rfc);
    CU_ASSERT_EQUAL(get_cascade_limit(rfc), 5);

    set_cascade_limit(0, rfc);
    CU_ASSERT_EQUAL(get_cascade_limit(rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_default_destructor_edge()
{
    ref_count_t *rfc = ref_count_create();

    int *fruit = allocate(sizeof(int), int_destructor, rfc);
    retain(fruit, rfc);

    void **apple = allocate(sizeof(void *), NULL, rfc);
    *apple = fruit;
    deallocate(apple, rfc);

    CU_ASSERT_EQUAL(rc(fruit, rfc), 0);
    ref_count_destroy(rfc);
}

void 
test_default_destructor_pointer_null()
{
    ref_count_t *rfc = ref_count_create();

    void **contains_ptr = allocate(sizeof(void *), NULL, rfc);
    int varible = 10;
    *contains_ptr = &varible; // not allocated

    deallocate(contains_ptr, rfc);
    ref_count_destroy(rfc);
}

void 
test_cleanup()
{
    ref_count_t *rfc = ref_count_create();
    int *object_1 = allocate(sizeof(int), int_destructor, rfc);
    int *object_2 = allocate(sizeof(int), int_destructor, rfc);

    retain(object_1, rfc);
    release(object_1, rfc);
    cleanup(rfc);

    CU_ASSERT_EQUAL(rc(object_1, rfc), 0);
    CU_ASSERT_EQUAL(rc(object_2, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_shutdown()
{
    ref_count_t *rfc = ref_count_create();

    allocate(20, NULL, rfc);
    shutdown(rfc);

    CU_ASSERT_TRUE(true);
    ref_count_destroy(rfc);
}

void 
test_shutdown_twice()
{
    ref_count_t *rfc = ref_count_create();
    int *object_1 = allocate(sizeof(int), int_destructor, rfc);
    int *object_2 = allocate(sizeof(int), int_destructor, rfc);

    retain(object_1, rfc);
    retain(object_2, rfc);

    shutdown(rfc);

    CU_ASSERT_EQUAL(rc(object_1, rfc), 0);
    CU_ASSERT_EQUAL(rc(object_2, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_null_pointer()
{
    ref_count_t *rfc = ref_count_create();

    CU_ASSERT_FALSE(retain(NULL, rfc));
    CU_ASSERT_FALSE(release(NULL, rfc));
    CU_ASSERT_EQUAL(rc(NULL, rfc), 0);
    CU_ASSERT_FALSE(deallocate(NULL, rfc));
    CU_ASSERT_FALSE(ref_contains(NULL, rfc));

    ref_count_destroy(rfc);
}

void 
test_return_early_and_invalid()
{
    ref_count_t *rfc = ref_count_create();
    int varible = 30;

    CU_ASSERT_FALSE(retain(&varible, rfc));
    CU_ASSERT_FALSE(release(&varible, rfc));
    CU_ASSERT_FALSE(deallocate(&varible, rfc));
    CU_ASSERT_EQUAL(rc(&varible, rfc), 0);

    default_destructor(&varible, rfc);
    ref_count_destroy(rfc);
}

void 
test_shutdown_prio()
{
    ref_count_t *rfc = ref_count_create();
    void *db = allocate(10, NULL, rfc);
    void *object = allocate(10, NULL, rfc);

    retain(db, rfc);
    retain(object, rfc);

    shutdown(rfc);

    CU_ASSERT_EQUAL(rc(db, rfc), 0);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    ref_count_destroy(rfc);
}

void 
test_shutdown_all()
{
    ref_count_t *rfc = ref_count_create();

    void *object_1 = allocate(1, NULL, rfc);
    void *object_2 = allocate(1, NULL, rfc);
    void *object_3 = allocate(1, NULL, rfc);
    void *object_4 = allocate(1, NULL, rfc);
    void *object_5 = allocate(1, NULL, rfc);
    void *object_6 = allocate(1, NULL, rfc);

    retain(object_1, rfc);
    retain(object_2, rfc);
    retain(object_3, rfc);
    retain(object_4, rfc);
    retain(object_5, rfc);
    retain(object_6, rfc);

    shutdown(rfc);

    CU_ASSERT_EQUAL(rc(object_1, rfc), 0);
    CU_ASSERT_NOT_EQUAL(rc(object_1, rfc), 1);
    ref_count_destroy(rfc);
}

void 
test_cleanup_and_shutdown_empty()
{
    ref_count_t *rfc = ref_count_create();
    cleanup(rfc);
    shutdown(rfc);

    CU_ASSERT_TRUE(true);
    ref_count_destroy(rfc);
}

// MEMORY SPACE TESTS

void 
mem_create_destroy()
{
    memory_space_t *new_mem_space = create_new_memory_space(50, 0.5);
    CU_ASSERT_PTR_NOT_NULL_FATAL(new_mem_space);

    CU_ASSERT_DOUBLE_EQUAL(get_threshold(new_mem_space), 0.5, 0.001);
    CU_ASSERT_EQUAL(get_garbage(new_mem_space), 0);
    CU_ASSERT_EQUAL(get_total_memory(new_mem_space), 0);

    destroy_memory_space(new_mem_space);
}

void 
mem_destroy_empty()
{
    memory_space_t *new_mem_space = create_new_memory_space(10, 0.5);

    destroy_memory_space(new_mem_space);
}

void 
mem_allocate_block()
{
    memory_space_t *mem_space = create_new_memory_space(50, 0.5);
    size_t total_mem = 0;
    for (size_t i = 0; i < 10; i++)
    {
        void *ptr = memory_allocate(mem_space, 10);
        CU_ASSERT_PTR_NOT_NULL(ptr);

        memory_block_t *mem_block = get_memory_block(mem_space, ptr);
        CU_ASSERT_TRUE(mem_block_is_taken(mem_block));
        CU_ASSERT_EQUAL(get_block_size(mem_block), 10);
        CU_ASSERT_PTR_EQUAL(get_block_pointer(mem_block), ptr);

        total_mem += 10;
    }

    CU_ASSERT_EQUAL(total_mem, get_total_memory(mem_space));
    destroy_memory_space(mem_space);
}

void 
mem_reuse_allocated_block()
{
    memory_space_t *mem_space = create_new_memory_space(10, 2.0);
    void *pointer_1 = memory_allocate(mem_space, 16);
    memory_free(mem_space, pointer_1);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 16);

    void *pointer_2 = memory_allocate(mem_space, 16);
    CU_ASSERT_EQUAL(pointer_1, pointer_2);
    CU_ASSERT_EQUAL(get_garbage(mem_space), 0);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 16);

    destroy_memory_space(mem_space);
}

void 
mem_free()
{
    memory_space_t *mem_space = create_new_memory_space(50, 0.5);
    void **pointers = calloc(10, sizeof(void *));

    size_t total_mem = 0;
    for (size_t i = 0; i < 10; i++)
    {
        void *ptr = memory_allocate(mem_space, 10);
        pointers[i] = ptr;
        total_mem += 10;
    }

    CU_ASSERT_EQUAL(get_total_memory(mem_space), 100);

    for (size_t j = 0; j < 4; j++)
    {
        memory_free(mem_space, pointers[j]);
    }
    CU_ASSERT_EQUAL(get_garbage(mem_space), 40);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 100);

    memory_free(mem_space, pointers[4]);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 40);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 90);

    memory_free(mem_space, pointers[5]);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 30);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 70);

    memory_free(mem_space, pointers[6]);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 20);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 50);

    memory_free(mem_space, pointers[7]);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 10);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 30);

    memory_free(mem_space, pointers[8]);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 0);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 10);

    memory_free(mem_space, pointers[9]);

    CU_ASSERT_EQUAL(get_garbage(mem_space), 0);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 0);

    destroy_memory_space(mem_space);
    free(pointers);
}

void 
mem_find_available_memory()
{
    memory_space_t *mem_space = create_new_memory_space(10, 1.0);
    memory_block_t *mem_block = find_available_memory(8, mem_space);

    CU_ASSERT_PTR_NULL(mem_block);
    destroy_memory_space(mem_space);
}

void 
mem_find_available_memory_large_block()
{
    memory_space_t *mem_space = create_new_memory_space(10, 2.0);
    void *pointer = memory_allocate(mem_space, 32);
    memory_free(mem_space, pointer);

    memory_block_t *block = find_available_memory(12, mem_space);

    CU_ASSERT_PTR_NOT_NULL(block);
    CU_ASSERT_EQUAL(get_block_size(block), 32);

    destroy_memory_space(mem_space);
}

void 
mem_free_garbage_empty()
{
    memory_space_t *mem_space = create_new_memory_space(10, 0.5);
    free_garbage(mem_space);

    CU_ASSERT_EQUAL(get_total_memory(mem_space), 0);
    CU_ASSERT_EQUAL(get_garbage(mem_space), 0);

    destroy_memory_space(mem_space);
}

void 
mem_allocate_garbage()
{
    memory_space_t *mem_space = create_new_memory_space(10, 10.0);
    void *pointer_1 = memory_allocate(mem_space, 16);
    void *pointer_2 = memory_allocate(mem_space, 16);

    memory_free(mem_space, pointer_1);
    memory_free(mem_space, pointer_2);

    void *pointer_3 = memory_allocate(mem_space, 32);

    CU_ASSERT_PTR_NULL(pointer_3);
    CU_ASSERT_EQUAL(get_garbage(mem_space), 32);
    CU_ASSERT_EQUAL(get_total_memory(mem_space), 32);

    destroy_memory_space(mem_space);
}

void 
mem_find_avalible_all_taken()
{
    memory_space_t *mem_space = create_new_memory_space(10, 1);
    void *pointer_1 = memory_allocate(mem_space, 16);
    void *pointer_2 = memory_allocate(mem_space, 16);

    CU_ASSERT_PTR_NOT_NULL(pointer_1);
    CU_ASSERT_PTR_NOT_NULL(pointer_2);

    memory_block_t *block = find_available_memory(16, mem_space);
    CU_ASSERT_PTR_NULL(block);

    destroy_memory_space(mem_space);
}

// DEFAULT DESTRUCTOR TESTS

void 
test_allocate_def_dest()
{
    ref_count_t *rfc = ref_count_create();
    int *object = allocate(sizeof(int), NULL, rfc);

    CU_ASSERT_PTR_NOT_NULL(object);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    retain(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 1);

    release(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_allocate_array_def_dest()
{
    ref_count_t *rfc = ref_count_create();
    int *array = allocate_array(3, sizeof(int), NULL, rfc);
    retain(array, rfc);
    CU_ASSERT_EQUAL(rc(array, rfc), 1);

    CU_ASSERT_PTR_NOT_NULL(array);

    release(array, rfc);
    CU_ASSERT_EQUAL(rc(array, rfc), 0);
    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_retain_release_def_dest()
{
    ref_count_t *rfc = ref_count_create();
    int *object = allocate(sizeof(int), NULL, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    retain(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 1);

    retain(object, rfc);
    retain(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 3);

    release(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 2);

    release(object, rfc);
    release(object, rfc);
    CU_ASSERT_EQUAL(rc(object, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_cleanup_def_dest()
{
    ref_count_t *rfc = ref_count_create();
    int *object_1 = allocate(sizeof(int), NULL, rfc);
    int *object_2 = allocate(sizeof(int), NULL, rfc);

    retain(object_1, rfc);
    release(object_1, rfc);
    cleanup(rfc);

    CU_ASSERT_EQUAL(rc(object_1, rfc), 0);
    CU_ASSERT_EQUAL(rc(object_2, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

void 
test_shutdown_def_dest()
{
    ref_count_t *rfc = ref_count_create();
    int *object_1 = allocate(sizeof(int), NULL, rfc);
    int *object_2 = allocate(sizeof(int), NULL, rfc);

    retain(object_1, rfc);
    retain(object_2, rfc);

    shutdown(rfc);

    CU_ASSERT_EQUAL(rc(object_1, rfc), 0);
    CU_ASSERT_EQUAL(rc(object_2, rfc), 0);

    shutdown(rfc);
    ref_count_destroy(rfc);
}

int 
main()
{
    if (CU_initialize_registry() != CUE_SUCCESS)
        return CU_get_error();

    CU_pSuite test_suite = CU_add_suite("Tests for reference count", init_suite, clean_suite);
    CU_pSuite memory_space_test_suite = CU_add_suite("Tests for memory space", init_suite, clean_suite);
    CU_pSuite destructor_test_suite = CU_add_suite("Tests for default destructors", init_suite, clean_suite);
    if (test_suite == NULL || memory_space_test_suite == NULL || destructor_test_suite == NULL)
    {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if (
        (CU_add_test(test_suite, "Test create/destroy ref_count", test_create_destroy) == NULL) ||
        (CU_add_test(test_suite, "Test allocate", test_allocate_and_rc) == NULL) ||
        (CU_add_test(test_suite, "Test allocate array", test_allocate_array) == NULL) ||
        (CU_add_test(test_suite, "Test retain and release", test_retain_release) == NULL) ||
        (CU_add_test(test_suite, "Test release already zero", test_already_zero_release) == NULL) ||
        (CU_add_test(test_suite, "Test invalid deallocate", test_deallocate_invalid) == NULL) ||
        (CU_add_test(test_suite, "Test deallocate miss", test_deallocate_miss) == NULL) ||
        (CU_add_test(test_suite, "Test basic set and get cascade limit", test_cascade_limit_basic) == NULL) ||
        (CU_add_test(test_suite, "Test default destructor, object that has a pointer to an other object", test_default_destructor_edge) == NULL) ||
        (CU_add_test(test_suite, "Test default destructor, object that has a pointer to a local varible", test_default_destructor_pointer_null) == NULL) ||
        (CU_add_test(test_suite, "Test cleanup", test_cleanup) == NULL) ||
        (CU_add_test(test_suite, "Test shutdown", test_shutdown) == NULL) ||
        (CU_add_test(test_suite, "Test shutdown twice", test_shutdown_twice) == NULL) ||
        (CU_add_test(test_suite, "Test null pointer", test_null_pointer) == NULL) ||
        (CU_add_test(test_suite, "Test early return and invaild pointers", test_return_early_and_invalid) == NULL) ||
        (CU_add_test(test_suite, "Test shutdown prio", test_shutdown_prio) == NULL) ||
        (CU_add_test(test_suite, "Test shutdown all", test_shutdown_all) == NULL) ||
        (CU_add_test(test_suite, "Test cleanup and shutdown empty", test_cleanup_and_shutdown_empty) == NULL) ||

        (CU_add_test(memory_space_test_suite, "Test create/destroy memory space", mem_create_destroy) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test memory destroy empty space", mem_destroy_empty) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test allocate memory blocks", mem_allocate_block) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test reuse allocated block", mem_reuse_allocated_block) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test free memory blocks", mem_free) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test find available memory", mem_find_available_memory) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test find available larger block of memory", mem_find_available_memory_large_block) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test free garbage empty space", mem_free_garbage_empty) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test allocate garbage", mem_allocate_garbage) == NULL) ||
        (CU_add_test(memory_space_test_suite, "Test find avalible memory, all taken", mem_find_avalible_all_taken) == NULL) ||

        (CU_add_test(destructor_test_suite, "Test default destructor for allocate", test_allocate_def_dest) == NULL) ||
        (CU_add_test(destructor_test_suite, "Test default destructor for allocate array", test_allocate_array_def_dest) == NULL) ||
        (CU_add_test(destructor_test_suite, "Test default destructor for retain and release", test_retain_release_def_dest) == NULL) ||
        (CU_add_test(destructor_test_suite, "Test default destructor for cleanup", test_cleanup_def_dest) == NULL) ||
        (CU_add_test(destructor_test_suite, "Test default destructor for shutdown", test_shutdown_def_dest) == NULL) ||
        0)
    {
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    CU_cleanup_registry();
    return CU_get_error();
}