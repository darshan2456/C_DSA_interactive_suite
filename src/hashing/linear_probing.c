#include "array.h"
#include "hash.h"
#include <limits.h>
#include <safe_input.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// below function is a helper function local to this file is not supposed to used as an API in other
// modules
static int next_prime(int n)
{
    if (n <= 1)
    {
        return 2;
    }
    int size = sizeof(PRIMES) / sizeof(PRIMES[0]);
    for (int i = n < size - 1 ? n + 1 : size; i < size; i++)
    {
        if (PRIMES[i])
        {
            return i;
        }
    }
    // No prime greater than n fits in the table (n is near its upper bound).
    // Fall back to the largest prime <= n so the multiplier stays a positive
    // prime and hash_function never yields a negative (out-of-bounds) index.
    for (int i = (n < size ? n : size - 1); i >= 2; i--)
    {
        if (PRIMES[i])
        {
            return i;
        }
    }
    return 1;
}

int hash_function(int value, int length_of_array, bool show_steps)
{
    if (length_of_array <= 0)
    {
        return -1;
    }
    int next_prime_no = next_prime(length_of_array);
    long long incremented = (long long)value + 1;
    long long product = incremented * next_prime_no;
    int raw_hash = (int)(product % length_of_array);
    int hash = raw_hash;
    if (hash < 0)
    {
        hash += length_of_array;
    }
    if (show_steps)
    {
        printf("\n--- Hash Function Steps ---\n");
        printf("  Input value (key)         : %d\n", value);
        printf("  Table size (length)       : %d\n", length_of_array);
        printf("  Hash multiplier           : %d\n", next_prime_no);
        printf("  Step 1 (value + 1)        : %d + 1 = %lld\n", value, incremented);
        printf("  Step 2 (multiply)        : %lld * %d = %lld\n", incremented, next_prime_no,
               product);
        printf("  Step 3 (modulo table size): %lld %% %d = %d\n", product, length_of_array,
               raw_hash);
        if (raw_hash < 0)
        {
            printf("  Step 4 (adjust negative)  : %d + %d = %d\n", raw_hash, length_of_array, hash);
        }
        printf("  Final hash index          : %d\n", hash);
        printf("---------------------------\n");
    }
    return hash;
}

bool linear_probing_insert(int arr[], int length_of_array, int value, bool show_steps)
{
    if (arr == NULL || length_of_array <= 0 || value == HASH_EMPTY_SLOT)
        return false;

    int base = hash_function(value, length_of_array, false);
    for (int i = 0; i < length_of_array; i++)
    {
        int index = (int)(((long long)base + i) % length_of_array);
        if (show_steps)
            printf("  Probe %d: (%d + %d) %% %d = %d [%s]\n", i, base, i, length_of_array, index,
                   arr[index] == HASH_EMPTY_SLOT ? "empty" : "occupied");
        if (arr[index] == HASH_EMPTY_SLOT)
        {
            arr[index] = value;
            return true;
        }
    }
    return false;
}

int linear_probing_search(int arr[], int length_of_array, int search_val, bool show_steps)
{
    if (arr == NULL || length_of_array <= 0)
        return -1;

    int base = hash_function(search_val, length_of_array, false);
    for (int i = 0; i < length_of_array; i++)
    {
        int index = (int)(((long long)base + i) % length_of_array);
        if (show_steps)
            printf("  Probe %d: (%d + %d) %% %d = %d [%s]\n", i, base, i, length_of_array, index,
                   arr[index] == HASH_EMPTY_SLOT ? "empty" : "occupied");
        if (arr[index] == search_val && arr[index] != HASH_EMPTY_SLOT)
            return index;
        if (arr[index] == HASH_EMPTY_SLOT)
            break;
    }
    return -1;
}
