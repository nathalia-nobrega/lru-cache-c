# LRU Cache Implementation in C

An implementation of an LRU (Least Recently Used) Cache data structure in C, combining a hash table with a doubly-linked list for O(1) time complexity on core operations.


## Features

- **O(1) Time Complexity** for `get()` and `put()` operations
- **Doubly-Linked List** for maintaining access order
- **Hash Table** for constant-time lookups
- **Automatic Eviction** of least recently used items when capacity is reached
- **Sentinel Nodes** (dummy head/tail) for simplified edge case handling
- **FNV-1a Hash Function** for efficient key distribution
- **Manual Memory Management** with proper cleanup

### Core Operations

| Operation | Time Complexity | Description |
|-----------|----------------|-------------|
| `create_lru_cache()` | O(1) | Initialize cache with given capacity |
| `put(key, value)` | O(1)* | Insert or update key-value pair |
| `get(key)` | O(1)* | Retrieve value and mark as recently used |
| `destroy_lru_cache()` | O(n) | Free all allocated memory |

*Assuming minimal hash collisions

## Knows issues and Current Limitations

1. **Hash Collision Handling** ⚠️
   - Current implementation does not handle hash collisions
   - If two keys hash to the same index, the second key overwrites the first
   - **Mitigation**: Choose `table_size >> capacity` to minimize collision probability
   - **Planned Fix**: Implement chaining (linked list per bucket)

2. **Memory Management in destroy_lru_cache()** ⚠️
   - Current implementation iterates hash table instead of linked list
   - May cause double-free issues with collision-free keys
   - **Planned Fix**: Iterate only the doubly-linked list for cleanup


## Development Notes

**Hash Function Choice**: FNV-1a was selected over djb2 for its better avalanche effect, being more modern and for being simple.

**Design Decision**: Sentinel nodes eliminate special-case handling for empty lists and boundary operations, improving code maintainability.

**Table Size**: Recommended ratio is `table_size = capacity * 2` to balance memory usage and collision probability.

## References & Study Materials

<!-- Add your learning resources here -->

* [Lista Duplamente Encadeada, Prof André Sergio, UFPR](https://www.inf.ufpr.br/gregio/CI1001/ListaDuplamenteEncadeada.pdf)
* [LRU Cache - Redis](https://redis.io/glossary/lru-cache/)
* [Why Use A Doubly Linked List and HashMap for a LRU Cache Instead of a Deque?](https://stackoverflow.com/questions/54730706/why-use-a-doubly-linked-list-and-hashmap-for-a-lru-cache-instead-of-a-deque)
* [Cache replacement policies](https://en.wikipedia.org/wiki/Cache_replacement_policies)

---