#pragma once

#include <assert.h>
#include <stdint.h>

static inline int is_digit(char c)
{
    return c >= '0' && c <= '9';
}

static inline int to_digit(char c)
{
    assert(is_digit(c));
    return c - '0';
}

// Read an unsigned decimal number and leave the cursor on the first non-digit.
static inline uint64_t parse_u64(const char** p)
{
    uint64_t n = 0;
    while (is_digit(**p)) {
        n = n * 10 + (uint64_t)(**p - '0');
        ++*p;
    }
    return n;
}

// Read an unsigned decimal number and leave the cursor on the first non-digit.
static inline uint32_t parse_u32(const char** p)
{
    uint32_t n = 0;
    while (is_digit(**p)) {
        n = n * 10 + (uint32_t)(**p - '0');
        ++*p;
    }
    return n;
}

// Read an optionally negative decimal number and leave the cursor on the first non-digit.
static inline int32_t parse_i32(const char** p)
{
    int32_t sign = 1;
    if (**p == '-') {
        sign = -1;
        ++*p;
    }
    return sign * (int32_t)parse_u32(p);
}

// Skip separators until the next digit or the end of the input.
// Treats '-' as a separator, e.g. ranges like "11-22".
static inline void skip_to_digit(const char** p)
{
    while (**p && !is_digit(**p)) ++*p;
}

// Skip separators until the next possibly negative number or the end of the input.
// Stops on a '-' only when a digit follows it, so "x=-3" stops on the '-'
// but a lone "-" or "->" is still skipped.
static inline void skip_to_number(const char** p)
{
    while (**p && !is_digit(**p) && !(**p == '-' && is_digit((*p)[1]))) ++*p;
}
