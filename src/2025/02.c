#include "lib/parse.h"
#include "lib/print.h"
#include "core/register.h"
#include <stdlib.h>

static void solve(const char* input)
{
    // int part_a = 0;
    // int part_b = 0;

    const char* p = input;
    while (*p) {
        uint64_t range_start = parse_u64(&p);
        skip_to_digit(&p); // Move past the `-`
        uint64_t range_end = parse_u64(&p);
        skip_to_digit(&p); // Move past the comma

        // TODO: use the range once part A is written
        (void)range_start;
        (void)range_end;
    }

    print_a("Not implemented");
    print_b("Not implemented");
}

REGISTER_SOLUTION(.year = 2025, .day = 2, .solve = solve)
