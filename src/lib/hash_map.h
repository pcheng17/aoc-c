#pragma once

// Hash map (the unordered_map equivalent)

// Most hand-rolled C hash maps use open addressing with linear probing.
// The keys and values live in flat arrays. You hash a key to a slot,
// and if that slot holds a different key you step to the next slot until
// you find the key or an empty slot. When the table gets half full, you
// double its size and re-insert every entry.

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    uint64_t* keys;
    int64_t* values;
    uint8_t* used;
    uint64_t cap;
    uint64_t len;
} HashMap;

static inline uint64_t hash64(uint64_t x) {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline void hash_map_init(HashMap* m, uint64_t cap) {
    m->cap = cap;
    m->len = 0;
    m->keys = calloc(cap, sizeof(*m->keys));
    m->values = calloc(cap, sizeof(*m->values));
    m->used = calloc(cap, sizeof(*m->used));
    if (!m->keys || !m->values || !m->used) {
        fprintf(stderr, "hash_map_init: out of memory");
        exit(1);
    }
}

static inline void hash_map_free(HashMap* m) {
    free(m->keys);
    free(m->values);
    free(m->used);
}

static inline uint64_t hash_map_slot(HashMap* m, uint64_t key) {
    uint64_t mask = m->cap - 1;
    uint64_t i = hash64(key) & mask;
    while (m->used[i] && m->keys[i] != key) {
        i = (i + 1) & mask;
    }
    return i;
}

static inline void hash_map_grow(HashMap* m) {
    HashMap out;
    hash_map_init(&out, m->cap * 2);
    for (uint64_t i = 0; i < m->cap; ++i) {
        if (m->used[i]) {
            uint64_t newSlot = hash_map_slot(&out, m->keys[i]);
            out.used[newSlot] = 1;
            out.keys[newSlot] = m->keys[i];
            out.values[newSlot] = m->values[i];
            ++out.len;
        }
    }
    hash_map_free(m);
    *m = out;
}
