# C HashMap

A simple hash map implementation in C with integer keys and values.

## Features

- **Integer keys and values** - Stores `int` to `int` mappings
- **Chaining** - Uses linked list chaining for collision resolution
- **Compile-time adjustable capacity** - Default 16,383 buckets
- **Error handling** - Returns error codes for failed operations

## API

```c
CustomHashMap* customHashMapCreate();
HashResult customHashMapPut(CustomHashMap* obj, int key, int value);
HashResult customHashMapGet(CustomHashMap* obj, int key);
HashResult customHashMapRemove(CustomHashMap* obj, int key);
void customHashMapFree(CustomHashMap* obj);
```

## Usage

```c
#include "hashmap.h"

CustomHashMap* map = customHashMapCreate();

// Insert
customHashMapPut(map, 1, 100);
customHashMapPut(map, 2, 200);

// Retrieve
HashResult res = customHashMapGet(map, 1);  // res.value = 100

// Remove
customHashMapRemove(map, 1);

// Cleanup
customHashMapFree(map);
```

## Build

```bash
gcc -o test_hashmap test_hashmap.c hashmap.c
```

## Error Codes

- `HASH_OK` - Success
- `HASH_ERR_NULL_PTR` - NULL pointer provided
- `HASH_ERR_NOT_FOUND` - Key not found
- `HASH_ERR_ALLOC_FAILED` - Memory allocation failed
