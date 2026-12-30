#include "array.h"
#include "hash.h"
#include <limits.h>
#include <safe_input.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

bool quadratic_probing_insert(int arr[], int length_of_array, int value, bool show_steps)
{
    if (arr == NULL || length_of_array <= 0 || value == HASH_EMPTY_SLOT)
        return false;

    int base = hash_function(value, length_of_array, false);
    for (int i = 0; i < length_of_array; i++)
    {
        int index = (int)(((long long)base + (long long)i * i) % length_of_array);
        if (show_steps)
            printf("  Probe %d: (%d + %d * %d) %% %d = %d [%s]\n", i, base, i, i,
                   length_of_array, index, arr[index] == HASH_EMPTY_SLOT ? "empty" : "occupied");
        if (arr[index] == HASH_EMPTY_SLOT)
        {
            arr[index] = value;
            return true;
        }
    }
    return false;
}

int quadratic_probing_search(int arr[], int length_of_array, int search_val, bool show_steps)
{
    if (arr == NULL || length_of_array <= 0)
        return -1;

    int base = hash_function(search_val, length_of_array, false);
    for (int i = 0; i < length_of_array; i++)
    {
        int index = (int)(((long long)base + (long long)i * i) % length_of_array);
        if (show_steps)
            printf("  Probe %d: (%d + %d * %d) %% %d = %d [%s]\n", i, base, i, i,
                   length_of_array, index, arr[index] == HASH_EMPTY_SLOT ? "empty" : "occupied");
        if (arr[index] == search_val && arr[index] != HASH_EMPTY_SLOT)
            return index;
        if (arr[index] == HASH_EMPTY_SLOT)
            break;
    }
    return -1;
}
