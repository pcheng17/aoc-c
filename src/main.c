#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "core/input.h"
#include "core/solution.h"

#ifdef __APPLE__
#include <mach-o/getsect.h>
#include <mach-o/ldsyms.h>
#endif

int compare_solutions(const void* a, const void* b)
{
    const AoCSolution* sol_a = *(const AoCSolution**)a;
    const AoCSolution* sol_b = *(const AoCSolution**)b;

    if (sol_a->year != sol_b->year)
        return sol_a->year - sol_b->year;
    return sol_a->day - sol_b->day;
}

int main(int argc, char** argv)
{
    // No args: run everything. Year only: run that whole year. Year and day: run one day.
    const int target_year = argc >= 2 ? atoi(argv[1]) : -1;
    const int target_day = argc >= 3 ? atoi(argv[2]) : -1;

#ifdef __APPLE__
    unsigned long size = 0;
    const AoCSolution** start =
        (const AoCSolution**)getsectiondata(&_mh_execute_header, "__DATA", "aoc_solutions", &size);
    const AoCSolution** stop = start + (size / sizeof(AoCSolution*));
#else
    extern const AoCSolution* __start_aoc_solutions[];
    extern const AoCSolution* __stop_aoc_solutions[];
    const AoCSolution** start = __start_aoc_solutions;
    const AoCSolution** stop = __stop_aoc_solutions;
#endif

    qsort(start, (size_t)(stop - start), sizeof(AoCSolution*), compare_solutions);

    struct timespec ts_start, ts_end;

    double total_elapsed_ms = 0.0;
    int32_t solved_count = 0;

    for (const AoCSolution** s = start; s < stop; ++s)
    {
        const AoCSolution* sol = *s;
        if ((target_year < 0 || sol->year == target_year) && (target_day < 0 || sol->day == target_day))
        {
            printf("---- %04d, Day %02d  ----\n", sol->year, sol->day);

            char* input = aoc_read_input(sol->year, sol->day);
            if (!input)
            {
                fprintf(stderr, "Failed to read input\n");
                continue;
            }

            clock_gettime(CLOCK_MONOTONIC, &ts_start);
            sol->solve(input);
            clock_gettime(CLOCK_MONOTONIC, &ts_end);
            double elapsed_ms = (double)(ts_end.tv_sec - ts_start.tv_sec) * 1000.0 +
                                (double)(ts_end.tv_nsec - ts_start.tv_nsec) / 1000000.0;
            total_elapsed_ms += elapsed_ms;

            free(input);
            ++solved_count;
        }
    }

    printf("\n------- Summary -------\n");
    printf("Ran %d solution(s)\n", solved_count);
    printf("Total elapsed time: %.3f ms\n", total_elapsed_ms);

    return 0;
}
