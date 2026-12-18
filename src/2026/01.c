#include "lib/hash_map.h"
#include "lib/parse.h"
#include "lib/print.h"
#include "core/register.h"
#include <stdlib.h>

typedef uint64_t u64;
typedef int64_t i64;

static void solve(const char* input)
{
    u64 part_a = 0;
    u64 part_b = 0;

    HashMap m;
    hash_map_init(&m, 32);

    int64_t total = 0;

    const char* p = input;
    while (*p) {
        ++total;
        const uint32_t x = parse_u32(&p);
        int64_t v;

        if (hash_map_get(&m, x, &v)) {
            ++v;
        } else {
            hash_map_insert(&m, x, 1);
        }

        // Skip newline
        ++p;
    }

    u64 top3_keys[3];
    u64 bot3_keys[3];
    i64 top3[3] = {0, 0, 0};
    i64 bot3[3] = {total, total, total};

    for (u64 i = 0; i < m.cap; ++i) {
        if (!m.used[i]) {
            continue;
        }

        const i64 v = m.values[i];

        if (v > top3[0] || v > top3[1] || v > top3[2])
        {
            // If we're larger than any of the top3 currently stored,
            // store the value in the lowest spot, the key in the lowest spot.
            top3[0] = v;
            top3_keys[0] = m.keys[i];

            // Then we want to sort top3 in increasing order.
            // Keys need to follow that order.
        }

        for (u64 j = 0; j < 3; ++j) {
            if (v < bot3[j]) {
                bot3[j] = v;
                bot3_keys[j] = m.keys[i];
                break;
            }
        }
    }

    part_a = top3_keys[0] * top3_keys[1] * top3_keys[2];
    part_b = bot3_keys[0] * bot3_keys[1] * bot3_keys[2];

    print_a(part_a);
    print_b(part_b);
}

REGISTER_SOLUTION(.year = 2026, .day = 1, .solve = solve)
