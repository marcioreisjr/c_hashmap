#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdlib.h>
#include <stdbool.h>

/**
 * @brief Error codes for hashmap operations
 */
typedef enum {
    HASH_OK = 0,            /**< Operation successful */
    HASH_ERR_NULL_PTR,     /**< NULL pointer provided */
    HASH_ERR_NOT_FOUND,    /**< Key not found in hashmap */
    HASH_ERR_ALLOC_FAILED  /**< Memory allocation failed */
} HashError;

/**
 * @brief Result structure for hashmap operations
 */
typedef struct {
    int value;      /**< The value returned by the operation */
    HashError err;  /**< Error code indicating success or failure */
} HashResult;

/**
 * @brief Internal node structure for hashmap buckets
 */
typedef struct HashNode {
    int key;                    /**< The key stored in this node */
    int value;                  /**< The value stored in this node */
    struct HashNode* next;       /**< Pointer to next node in bucket chain */
} HashNode;

/**
 * @brief Main hashmap structure
 */
typedef struct {
    size_t len;                     /**< Number of key-value pairs in the hashmap */
    size_t table_cap;               /**< Capacity of the hash table */
    HashNode* buckets[16383];       /**< Array of bucket pointers */
} CustomHashMap;

/**
 * @brief Creates a new hashmap
 *
 * @return CustomHashMap* Pointer to the newly created hashmap, or NULL if allocation fails
 *
 * @note The hashmap must be freed using customHashMapFree() when no longer needed
 */
CustomHashMap* customHashMapCreate();

/**
 * @brief Inserts or updates a key-value pair in the hashmap
 *
 * @param obj   Pointer to the hashmap
 * @param key   The key to insert or update
 * @param value The value to associate with the key
 *
 * @return HashResult Result containing the operation status
 *
 * @retval res.err = HASH_OK on success
 * @retval res.err = HASH_ERR_NULL_PTR if obj is NULL
 * @retval res.err = HASH_ERR_ALLOC_FAILED if memory allocation fails
 */
HashResult customHashMapPut(CustomHashMap* obj, int key, int value);

/**
 * @brief Retrieves the value associated with a key
 *
 * @param obj Pointer to the hashmap
 * @param key The key to look up
 *
 * @return HashResult Result containing the value and operation status
 *
 * @retval res.value contains the value if found
 * @retval res.err = HASH_OK on success
 * @retval res.err = HASH_ERR_NULL_PTR if obj is NULL
 * @retval res.err = HASH_ERR_NOT_FOUND if key does not exist
 */
HashResult customHashMapGet(CustomHashMap* obj, int key);

/**
 * @brief Removes a key-value pair from the hashmap
 *
 * @param obj Pointer to the hashmap
 * @param key The key to remove
 *
 * @return HashResult Result containing the operation status
 *
 * @retval res.err = HASH_OK on success
 * @retval res.err = HASH_ERR_NULL_PTR if obj is NULL
 * @retval res.err = HASH_ERR_NOT_FOUND if key does not exist
 */
HashResult customHashMapRemove(CustomHashMap* obj, int key);

/**
 * @brief Frees all memory associated with the hashmap
 *
 * @param obj Pointer to the hashmap to free
 *
 * @note This function is safe to call with a NULL pointer
 */
void customHashMapFree(CustomHashMap* obj);

#endif /* HASHMAP_H */
