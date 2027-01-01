#include "array.h"
#include "hash.h"
#include <limits.h>
#include <safe_input.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static int gcd(int a, int b)
{
    while (b != 0)
    {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// secondary hash: the probe step size for double hashing. 1 + (value % (length - 1))
// always lands in [1, length - 1], so the step is never 0 (which would stall probing)
// and it depends on the key -- the defining property of double hashing. local helper,
// not meant to be used as an API in other modules.
static int second_hash(int value, int length_of_array, bool show_steps)
{
    if (length_of_array <= 1)
    {
        if (show_steps)
            printf("  Secondary hash step: 1 (single-slot table)\n");
        return 1; // single-slot table: step value is irrelevant, just stay non-zero
    }
    int step = 1 + (value % (length_of_array - 1));
    if (show_steps)
        printf("  Secondary hash: 1 + (%d %% %d) = %d\n", value, length_of_array - 1, step);
    if (step <= 0)
    {
        step += (length_of_array - 1);
        if (show_steps)
            printf("  Adjusted secondary hash: %d\n", step);
    }
    while (gcd(step, length_of_array) != 1)
    {
        if (show_steps)
            printf("  Step %d is not coprime with %d; trying the next step.\n", step,
                   length_of_array);
        step++;
        if (step >= length_of_array)
        {
            step = 1;
        }
    }
    if (show_steps)
        printf("  Secondary hash step used: %d\n", step);
    return step;
}

bool double_hashing_insert(int arr[], int length_of_array, int value, bool show_steps)
{
    if (arr == NULL || length_of_array <= 0 || value == HASH_EMPTY_SLOT)
        return false;

    int base = hash_function(value, length_of_array, false);
    int step = second_hash(value, length_of_array, show_steps);
    for (int i = 0; i < length_of_array; i++)
    {
        int index = (int)(((long long)base + (long long)i * step) % length_of_array);
        if (show_steps)
            printf("  Probe %d: (%d + %d * %d) %% %d = %d [%s]\n", i, base, i, step,
                   length_of_array, index, arr[index] == HASH_EMPTY_SLOT ? "empty" : "occupied");
        if (arr[index] == HASH_EMPTY_SLOT)
        {
            arr[index] = value;
            return true;
        }
    }
    return false;
}

int double_hashing_search(int arr[], int length_of_array, int search_val, bool show_steps)
{
    if (arr == NULL || length_of_array <= 0)
        return -1;

    int base = hash_function(search_val, length_of_array, false);
    int step = second_hash(search_val, length_of_array, show_steps);
    for (int i = 0; i < length_of_array; i++)
    {
        int index = (int)(((long long)base + (long long)i * step) % length_of_array);
        if (show_steps)
            printf("  Probe %d: (%d + %d * %d) %% %d = %d [%s]\n", i, base, i, step,
                   length_of_array, index, arr[index] == HASH_EMPTY_SLOT ? "empty" : "occupied");
        if (arr[index] == search_val && arr[index] != HASH_EMPTY_SLOT)
            return index;
        if (arr[index] == HASH_EMPTY_SLOT)
            break;
    }
    return -1;
}
