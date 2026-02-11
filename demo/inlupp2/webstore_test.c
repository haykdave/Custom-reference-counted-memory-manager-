#include <CUnit/Basic.h>
#include <string.h>
#include <stdlib.h>
#include "webstore.h"
#include "hash_table.h"
#include "cart.h"
#include "shelf.h"
#include "merchendise.h"

#define int_elem(x) (elem_t) { .integer=(x) }
#define ptr_elem(x) (elem_t) { .void_pointer=(x) }
#define string_elem(x) (elem_t) { .string=(x) }

int init_suite(void) {
  // Change this function if you want to do something *before* you
  // run a test suite
  return 0;
}

int clean_suite(void) {
  // Change this function if you want to do something *after* you
  // run a test suite
  return 0;
}


// These are example test functions. You should replace them with
// functions of your own.
void test_create_shelf_ht(void) {
  ioopm_hash_table_t *shelf_ht = ioopm_create_shelf_ht();
  CU_ASSERT_PTR_NOT_NULL(shelf_ht);
  CU_ASSERT_TRUE(ioopm_hash_table_is_empty(shelf_ht));
  ioopm_destroy_shelf_ht(shelf_ht);
}

void test_create_database(){
  db_t *db = ioopm_database_create();
  CU_ASSERT_PTR_NOT_NULL(db);
  ioopm_database_destroy(db);
}

void test_create_merch_ht(){
  ioopm_hash_table_t *merch_ht = ioopm_create_merch_ht();
  CU_ASSERT_PTR_NOT_NULL(merch_ht);
  CU_ASSERT_TRUE(ioopm_hash_table_is_empty(merch_ht));
  ioopm_merch_ht_destroy(merch_ht);
}


void test_add_merch(){
  db_t *db = ioopm_database_create();

  bool add_sucess = ioopm_add_merchendise("item", "desc", 100, db);
  CU_ASSERT_TRUE(add_sucess);

  bool null_sucess = ioopm_add_merchendise(NULL, "desc", 100, db);
  CU_ASSERT_FALSE(null_sucess);

  bool desc_null = ioopm_add_merchendise("godis", NULL, 15 , db);
  CU_ASSERT_FALSE(desc_null);

  bool price_null = ioopm_add_merchendise("godis", "desc", 0, db);
  CU_ASSERT_FALSE(price_null);

  bool add_same_sucess = ioopm_add_merchendise("item", "desc", 100, db);
  CU_ASSERT_FALSE(add_same_sucess);

  CU_ASSERT_TRUE(ioopm_hash_table_size(db->merch_ht) == 1);
  ioopm_database_destroy(db);
}

void test_lookup_merch(){
  db_t *db = ioopm_database_create();

  ioopm_add_merchendise("item", "desc", 100, db);
  ioopm_add_merchendise("item2", "desc2", 100, db);
  ioopm_add_merchendise("item3", "desc3", 100, db);
  merch_t * merch = ioopm_lookup_merch_ht("item", db);

  
  CU_ASSERT_STRING_EQUAL(merch->name, "item");
  CU_ASSERT_STRING_EQUAL(merch->description, "desc");
  ioopm_database_destroy(db);
}


void test_remove_merch(){
  db_t *db = ioopm_database_create();

  bool sucess = ioopm_add_merchendise("item", "desc", 100, db);
  CU_ASSERT_TRUE(ioopm_hash_table_size(db->merch_ht) == 1);
  CU_ASSERT_TRUE(sucess);

  ioopm_remove_merchendise(db, "item");
  CU_ASSERT_TRUE(ioopm_hash_table_size(db->merch_ht) == 0);

  bool remove_again = ioopm_remove_merchendise(db, "item");
  CU_ASSERT_FALSE(remove_again);

  bool remove_null = ioopm_remove_merchendise(db, NULL);
  CU_ASSERT_FALSE(remove_null);

  ioopm_database_destroy(db);
}

void test_edit_merch(){
  db_t *db = ioopm_database_create();
  ioopm_add_merchendise("item", "desc", 100, db);
  merch_t *merch_1 = ioopm_lookup_merch_ht("item", db);

  bool sucess = ioopm_edit_merchendise("item", "item2", "desc2", 5, db);
  CU_ASSERT_TRUE(sucess);
  merch_t *merch_2 = ioopm_lookup_merch_ht("item2", db);
  CU_ASSERT_EQUAL(merch_1, merch_2);
  CU_ASSERT_STRING_EQUAL(merch_2->description, "desc2");
  CU_ASSERT_EQUAL(merch_2->price, 5);

  ioopm_add_merchendise("item", "desc", 100, db);
  bool edit_once = ioopm_edit_merchendise("item", "item3", "desc3", 0, db);
  bool edit_same_name = ioopm_edit_merchendise("item2", "item3", "desc3", 0, db);
  CU_ASSERT_TRUE(edit_once);
  CU_ASSERT_FALSE(edit_same_name);
  ioopm_database_destroy(db);
}


void test_NULL_edit_merch(){
  db_t *db = ioopm_database_create();
  ioopm_add_merchendise("item", "desc", 100, db);

  bool old_name_null = ioopm_edit_merchendise(NULL, "item2", "desc2", 5, db);
  bool new_name_null = ioopm_edit_merchendise("item", NULL, "desc2", 0, db);
  
  CU_ASSERT_FALSE(old_name_null);
  CU_ASSERT_FALSE(new_name_null);

  bool desc_null = ioopm_edit_merchendise("item2", "item3", NULL, 0, db);
  CU_ASSERT_FALSE(desc_null);
  ioopm_database_destroy(db);
}

void test_merch_to_str_arr(){
    db_t *db = ioopm_database_create();

  ioopm_add_merchendise("ABC", "desc", 100, db);
  ioopm_add_merchendise("ZZZ", "desc2", 100, db);
  ioopm_add_merchendise("DEF", "desc3", 100, db);
  ioopm_add_merchendise("1", "desc3", 100, db);
  size_t size = 0;
  char ** arr=ioopm_merch_to_str_arr(db, &size);
  CU_ASSERT(size == 4)
  CU_ASSERT_STRING_EQUAL(arr[1], "ABC")
  CU_ASSERT_STRING_EQUAL(arr[2], "DEF")
  CU_ASSERT_STRING_EQUAL(arr[3], "ZZZ")
  CU_ASSERT_STRING_EQUAL(arr[0], "1")
  free(arr);
  ioopm_database_destroy(db);
}


void test_is_shelf_name() {
  CU_ASSERT_FALSE(ioopm_is_shelf_name(""));
  CU_ASSERT_FALSE(ioopm_is_shelf_name(NULL));
  CU_ASSERT_FALSE(ioopm_is_shelf_name("a35"));
  CU_ASSERT_FALSE(ioopm_is_shelf_name("a3"));
  CU_ASSERT_FALSE(ioopm_is_shelf_name("A355"));
  CU_ASSERT_TRUE(ioopm_is_shelf_name("A35"));
}

void test_carts(){
  db_t *db = ioopm_database_create();
  cart_t *cart = ioopm_create_cart(db);
  CU_ASSERT_PTR_NOT_NULL(cart);
  ioopm_add_merchendise("strumpor", "desc2", 5, db);
  merch_t *merch = ioopm_lookup_merch_ht("strumpor", db);
  ioopm_replenish("ABC", merch, 100, db);
  CU_ASSERT_TRUE(ioopm_add_to_cart(cart, "strumpor", 2, db));
  CU_ASSERT_TRUE(ioopm_add_to_cart(cart, "strumpor", 3, db));


  elem_t quantity_storage = int_elem(0);
  ioopm_hash_table_lookup(cart->cart_ht, string_elem("strumpor"), &quantity_storage);

  CU_ASSERT_TRUE(quantity_storage.integer == 3);

  CU_ASSERT_TRUE(ioopm_remove_from_cart(cart, "strumpor", db));
  CU_ASSERT_FALSE(ioopm_remove_from_cart(cart, "strumpor", db));

  ioopm_remove_cart(cart, db);
  CU_ASSERT_TRUE(ioopm_linked_list_is_empty(db->carts_list));
  ioopm_database_destroy(db);
}

void test_add_to_carts(){
  db_t *db = ioopm_database_create();
  ioopm_create_cart(db);

  ioopm_add_merchendise("strumpor", "desc2", 5, db);
  ioopm_replenish("ABC", ioopm_lookup_merch_ht("strumpor", db), 100, db);

  cart_t *cart = ioopm_get_cart(0, db);
  ioopm_add_to_cart(cart, "strumpor", 2, db);

  CU_ASSERT_EQUAL(cart->cart_id, 0);
  elem_t quantity = int_elem(0);
  merch_t *merch = ioopm_lookup_merch_ht("strumpor", db);
  ioopm_hash_table_lookup(cart->cart_ht, string_elem(merch->name), &quantity);

  CU_ASSERT_EQUAL(quantity.integer, 2);

  ioopm_remove_cart(cart, db);
  ioopm_database_destroy(db);
}

void test_remove_from_carts(){
  db_t *db = ioopm_database_create();
  ioopm_create_cart(db);

  ioopm_add_merchendise("strumpor", "desc2", 5, db);
  cart_t *cart = ioopm_get_cart(0, db);
  ioopm_remove_from_cart(cart, "strumpor", db);

  CU_ASSERT_EQUAL(cart->cart_id, 0);
  elem_t merch = ptr_elem(NULL);
  CU_ASSERT_FALSE(ioopm_hash_table_lookup(cart->cart_ht, ptr_elem(ioopm_lookup_merch_ht("strumpor", db)), &merch));

  ioopm_remove_cart(cart, db);
  CU_ASSERT_TRUE(ioopm_linked_list_is_empty(db->carts_list));
  ioopm_database_destroy(db);
}

void test_new_shelf(){
  db_t *db = ioopm_database_create();

  ioopm_add_merchendise("item", "desc", 100, db);
  merch_t *merch = ioopm_lookup_merch_ht("item", db);
  bool shelf_sucess = ioopm_new_shelf("A25", 5, merch, db);
  CU_ASSERT_TRUE(shelf_sucess);

  bool same_shelf_sucess = ioopm_new_shelf("A25", 5, merch, db);
  CU_ASSERT_FALSE(same_shelf_sucess);

  ioopm_database_destroy(db);
}

void test_replenish() {
  db_t *db = ioopm_database_create();

  CU_ASSERT_FALSE(ioopm_hash_table_has_key(db->shelf_ht, string_elem("A26")));

  ioopm_add_merchendise("item", "desc", 100, db);
  merch_t *merch = ioopm_lookup_merch_ht("item", db);
  ioopm_replenish("A26", merch, 8, db);

  CU_ASSERT_TRUE(ioopm_hash_table_has_key(db->shelf_ht, string_elem("A26")));
  shelf_t *shelf = ioopm_lookup_shelf_ht("A26", db);

  CU_ASSERT_EQUAL(8, shelf->quantity);
  CU_ASSERT_TRUE(ioopm_linked_list_contains(merch->location, string_elem("A26")));

  ioopm_database_destroy(db);
}

void test_checkout() {
  db_t *db = ioopm_database_create();
  ioopm_create_cart(db);


  ioopm_add_merchendise("strumpor", "desc2", 5, db);
  ioopm_add_merchendise("skor", "desc3", 50, db);

  ioopm_replenish("A27", ioopm_lookup_merch_ht("strumpor", db), 100, db);
  ioopm_replenish("B15", ioopm_lookup_merch_ht("skor", db), 50, db);

  cart_t *cart = ioopm_get_cart(0, db);
  shelf_t *shelf = ioopm_lookup_shelf_ht("A27", db);
  size_t cost = ioopm_calculate_cost(*cart, db);
  CU_ASSERT_TRUE(cost == 0);

  ioopm_add_to_cart(cart, "strumpor", 6, db);
  ioopm_add_to_cart(cart, "skor", 4, db);

  CU_ASSERT_TRUE(shelf->quantity == 100);
  CU_ASSERT_FALSE(ioopm_linked_list_is_empty(db->carts_list));

  cost = ioopm_calculate_cost(*cart, db);
  CU_ASSERT_TRUE(cost == 230);

  ioopm_checkout(cart, db);
  CU_ASSERT_TRUE(shelf->quantity == 94);
  CU_ASSERT_TRUE(ioopm_linked_list_is_empty(db->carts_list));

  ioopm_database_destroy(db);
}

void test_get_cart_and_cart_id(){
  db_t *db = ioopm_database_create();
  cart_t *cart1 = ioopm_create_cart(db);
  cart_t *cart2 = ioopm_create_cart(db);
  cart_t *cart3 = ioopm_create_cart(db);

  CU_ASSERT_EQUAL(cart1->cart_id, 0);
  CU_ASSERT_EQUAL(cart2->cart_id, 1);
  CU_ASSERT_EQUAL(cart3->cart_id, 2);

  cart_t *lookup_cart1 = ioopm_get_cart(0, db);
  cart_t *lookup_cart2 = ioopm_get_cart(1, db);
  cart_t *lookup_cart3 = ioopm_get_cart(2, db);

  ioopm_list_t *cart_ids = ioopm_get_cart_ids(db);
  elem_t *cart_id_storage = &(ptr_elem(NULL));

  size_t no_carts = ioopm_linked_list_size(cart_ids);

  for(size_t i = 0; i < no_carts; i++) {
    ioopm_linked_list_get(cart_ids, (int) i, &cart_id_storage);
    CU_ASSERT_EQUAL(cart_id_storage->integer, i);
  }

  CU_ASSERT_EQUAL(cart1, lookup_cart1);
  CU_ASSERT_EQUAL(cart2, lookup_cart2);
  CU_ASSERT_EQUAL(cart3, lookup_cart3);
  ioopm_linked_list_destroy(cart_ids);
  ioopm_database_destroy(db);
}

void test_lookup_shelf_ht(){
  db_t *db = ioopm_database_create();

  ioopm_add_merchendise("item", "desc", 100, db);
  merch_t *merch = ioopm_lookup_merch_ht("item", db);
  ioopm_new_shelf("A10", 5, merch, db);
  shelf_t *shelf = ioopm_lookup_shelf_ht("A10", db);
  CU_ASSERT_PTR_NOT_NULL(shelf);
  CU_ASSERT_STRING_EQUAL(shelf->name, "A10");
  CU_ASSERT_EQUAL(shelf->quantity, 5);
  CU_ASSERT_PTR_EQUAL(shelf->merch, merch);

  ioopm_database_destroy(db);
}

int main() {
  // First we try to set up CUnit, and exit if we fail
  if (CU_initialize_registry() != CUE_SUCCESS)
    return CU_get_error();

  // We then create an empty test suite and specify the name and
  // the init and cleanup functions
  CU_pSuite webstore_suite = CU_add_suite("My awesome test suite", init_suite, clean_suite);
  if (webstore_suite == NULL) {
      // If the test suite could not be added, tear down CUnit and exit
      CU_cleanup_registry();
      return CU_get_error();
  }

  // This is where we add the test functions to our test suite.
  // For each call to CU_add_test we specify the test suite, the
  // name or description of the test, and the function that runs
  // the test in question. If you want to add another test, just
  // copy a line below and change the information
  if (
    (CU_add_test(webstore_suite, "create database", test_create_database) == NULL) ||
    (CU_add_test(webstore_suite, "create merch hashtable", test_create_merch_ht) == NULL) ||
    (CU_add_test(webstore_suite, "create shelf ht", test_create_shelf_ht) == NULL) ||
    (CU_add_test(webstore_suite, "add merch", test_add_merch) == NULL) ||
    (CU_add_test(webstore_suite, "lookup merch", test_lookup_merch) == NULL) ||
    (CU_add_test(webstore_suite, "remove merch", test_remove_merch) == NULL) ||
    (CU_add_test(webstore_suite, "merch to string array", test_merch_to_str_arr) == NULL) ||
    (CU_add_test(webstore_suite, "is shelf name", test_is_shelf_name) == NULL) ||
    (CU_add_test(webstore_suite, "edit merch", test_edit_merch) == NULL) ||
    (CU_add_test(webstore_suite, "edit merch with null pointers", test_NULL_edit_merch) == NULL) ||
    (CU_add_test(webstore_suite, "cart functions", test_carts) == NULL) ||
    (CU_add_test(webstore_suite, "create new shelf", test_new_shelf) == NULL) ||
    (CU_add_test(webstore_suite, "create add to cart", test_add_to_carts) == NULL) ||
    (CU_add_test(webstore_suite, "create add to cart", test_remove_from_carts) == NULL) ||
    (CU_add_test(webstore_suite, "replenish stock", test_replenish) == NULL) ||
    (CU_add_test(webstore_suite, "checkout cart", test_checkout) == NULL) ||
    (CU_add_test(webstore_suite, "get cart and cart ids", test_get_cart_and_cart_id) == NULL) ||
    (CU_add_test(webstore_suite, "lookup shelf ht", test_lookup_shelf_ht) == NULL) ||

    0
  )
    {
      // If adding any of the tests fails, we tear down CUnit and exit
      CU_cleanup_registry();
      return CU_get_error();
    }

  // Set the running mode. Use CU_BRM_VERBOSE for maximum output.
  // Use CU_BRM_NORMAL to only print errors and a summary
  CU_basic_set_mode(CU_BRM_VERBOSE);

  // This is where the tests are actually run!
  CU_basic_run_tests();

  // Tear down CUnit before exiting
  CU_cleanup_registry();
  return CU_get_error();
} 