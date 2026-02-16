#include <stdio.h>
#include <assert.h>
#include "hashmap.h"

static int tests_run = 0;
static int tests_passed = 0;

#define TEST(name) void test_##name()
#define RUN_TEST(name) do { \
    printf("Running %s... ", #name); \
    tests_run++; \
    test_##name(); \
    printf("PASSED\n"); \
    tests_passed++; \
} while(0)

#define ASSERT_EQ(a, b) assert((a) == (b))
#define ASSERT_TRUE(x) assert((x) == true)
#define ASSERT_FALSE(x) assert((x) == false)

TEST(test_create) {
    CustomHashMap* map = customHashMapCreate();
    ASSERT_TRUE(map != NULL);
    ASSERT_EQ(map->len, 0);
    customHashMapFree(map);
}

TEST(test_put_single) {
    CustomHashMap* map = customHashMapCreate();
    HashResult res = customHashMapPut(map, 1, 100);
    ASSERT_EQ(res.err, HASH_OK);
    ASSERT_EQ(map->len, 1);
    customHashMapFree(map);
}

TEST(test_put_update_existing) {
    CustomHashMap* map = customHashMapCreate();
    customHashMapPut(map, 1, 100);
    HashResult res = customHashMapPut(map, 1, 200);
    ASSERT_EQ(res.err, HASH_OK);
    ASSERT_EQ(map->len, 1);
    
    HashResult get = customHashMapGet(map, 1);
    ASSERT_EQ(get.value, 200);
    customHashMapFree(map);
}

TEST(test_get_existing) {
    CustomHashMap* map = customHashMapCreate();
    customHashMapPut(map, 42, 1234);
    HashResult res = customHashMapGet(map, 42);
    ASSERT_EQ(res.err, HASH_OK);
    ASSERT_EQ(res.value, 1234);
    customHashMapFree(map);
}

TEST(test_get_not_found) {
    CustomHashMap* map = customHashMapCreate();
    HashResult res = customHashMapGet(map, 999);
    ASSERT_EQ(res.err, HASH_ERR_NOT_FOUND);
    customHashMapFree(map);
}

TEST(test_get_null_ptr) {
    HashResult res = customHashMapGet(NULL, 1);
    ASSERT_EQ(res.err, HASH_ERR_NULL_PTR);
}

TEST(test_put_null_ptr) {
    HashResult res = customHashMapPut(NULL, 1, 100);
    ASSERT_EQ(res.err, HASH_ERR_NULL_PTR);
}

TEST(test_remove_existing) {
    CustomHashMap* map = customHashMapCreate();
    customHashMapPut(map, 1, 100);
    ASSERT_EQ(map->len, 1);
    
    HashResult res = customHashMapRemove(map, 1);
    ASSERT_EQ(res.err, HASH_OK);
    ASSERT_EQ(map->len, 0);
    
    HashResult get = customHashMapGet(map, 1);
    ASSERT_EQ(get.err, HASH_ERR_NOT_FOUND);
    customHashMapFree(map);
}

TEST(test_remove_not_found) {
    CustomHashMap* map = customHashMapCreate();
    HashResult res = customHashMapRemove(map, 1);
    ASSERT_EQ(res.err, HASH_ERR_NOT_FOUND);
    customHashMapFree(map);
}

TEST(test_remove_null_ptr) {
    HashResult res = customHashMapRemove(NULL, 1);
    ASSERT_EQ(res.err, HASH_ERR_NULL_PTR);
}

TEST(test_free_null_ptr) {
    customHashMapFree(NULL);
}

TEST(test_multiple_keys) {
    CustomHashMap* map = customHashMapCreate();
    
    customHashMapPut(map, 1, 10);
    customHashMapPut(map, 2, 20);
    customHashMapPut(map, 3, 30);
    customHashMapPut(map, 4, 40);
    customHashMapPut(map, 5, 50);
    
    ASSERT_EQ(map->len, 5);
    
    ASSERT_EQ(customHashMapGet(map, 1).value, 10);
    ASSERT_EQ(customHashMapGet(map, 2).value, 20);
    ASSERT_EQ(customHashMapGet(map, 3).value, 30);
    ASSERT_EQ(customHashMapGet(map, 4).value, 40);
    ASSERT_EQ(customHashMapGet(map, 5).value, 50);
    
    customHashMapFree(map);
}

TEST(test_hash_collision) {
    CustomHashMap* map = customHashMapCreate();
    
    int key1 = 0;
    int key2 = 16383;
    
    customHashMapPut(map, key1, 100);
    customHashMapPut(map, key2, 200);
    
    ASSERT_EQ(map->len, 2);
    ASSERT_EQ(customHashMapGet(map, key1).value, 100);
    ASSERT_EQ(customHashMapGet(map, key2).value, 200);
    
    customHashMapFree(map);
}

TEST(test_remove_middle_of_chain) {
    CustomHashMap* map = customHashMapCreate();
    
    int key1 = 0;
    int key2 = 16383;
    int key3 = 32766;
    
    customHashMapPut(map, key1, 1);
    customHashMapPut(map, key2, 2);
    customHashMapPut(map, key3, 3);
    
    HashResult res = customHashMapRemove(map, key2);
    ASSERT_EQ(res.err, HASH_OK);
    ASSERT_EQ(map->len, 2);
    
    ASSERT_EQ(customHashMapGet(map, key1).value, 1);
    ASSERT_EQ(customHashMapGet(map, key3).value, 3);
    ASSERT_EQ(customHashMapGet(map, key2).err, HASH_ERR_NOT_FOUND);
    
    customHashMapFree(map);
}

int main() {
    printf("=== HashMap Test Suite ===\n\n");
    
    RUN_TEST(test_create);
    RUN_TEST(test_put_single);
    RUN_TEST(test_put_update_existing);
    RUN_TEST(test_get_existing);
    RUN_TEST(test_get_not_found);
    RUN_TEST(test_get_null_ptr);
    RUN_TEST(test_put_null_ptr);
    RUN_TEST(test_remove_existing);
    RUN_TEST(test_remove_not_found);
    RUN_TEST(test_remove_null_ptr);
    RUN_TEST(test_free_null_ptr);
    RUN_TEST(test_multiple_keys);
    RUN_TEST(test_hash_collision);
    RUN_TEST(test_remove_middle_of_chain);
    
    printf("\n=== Results: %d/%d tests passed ===\n", tests_passed, tests_run);
    
    return tests_passed == tests_run ? 0 : 1;
}
