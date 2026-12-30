#include "hash.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    int values[] = {INT_MIN, -1000, -2, -1, 0, 1, 42, 1000, INT_MAX};
    int sizes[] = {1, 2, 5, 10, 31, 1000};
    assert(hash_function(1, 0, false) == -1);
    assert(hash_function(1, -1, true) == -1);

    for (unsigned i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
    {
        for (unsigned j = 0; j < sizeof(sizes) / sizeof(sizes[0]); ++j)
        {
            int index = hash_function(values[i], sizes[j], false);
            assert(index >= 0 && index < sizes[j]);
            /* A visible calculation must return the same index as the silent one. */
            if (j == 2)
                assert(hash_function(values[i], sizes[j], true) == index);
        }
    }

    bool (*insert[])(int[], int, int, bool) = {linear_probing_insert, quadratic_probing_insert,
                                               double_hashing_insert};
    int (*search[])(int[], int, int, bool) = {linear_probing_search, quadratic_probing_search,
                                              double_hashing_search};
    for (unsigned method = 0; method < sizeof(insert) / sizeof(insert[0]); ++method)
    {
        int quiet[5] = {0}, visible[5] = {0};
        /* Keys 1 and 6 share their initial index in a table of size 5. */
        assert(hash_function(1, 5, false) == hash_function(6, 5, false));
        assert(insert[method](quiet, 5, 1, false));
        assert(insert[method](quiet, 5, 6, false));
        assert(insert[method](visible, 5, 1, true));
        assert(insert[method](visible, 5, 6, true));
        assert(memcmp(quiet, visible, sizeof(quiet)) == 0);
        int index = search[method](quiet, 5, 6, false);
        assert(index >= 0 && quiet[index] == 6);
        assert(index != hash_function(6, 5, false));
        assert(search[method](visible, 5, 6, true) == index);
        assert(search[method](quiet, 5, 99, false) == -1);
        assert(!insert[method](quiet, 0, 1, false));
        assert(!insert[method](quiet, 5, HASH_EMPTY_SLOT, false));
        assert(search[method](quiet, 0, 1, false) == -1);
        assert(search[method](quiet, 5, HASH_EMPTY_SLOT, false) == -1);
    }

    Node* buckets[5] = {0};
    int bucket = hash_function(6, 5, false);
    assert(separate_chaining_insert(buckets, 5, 6));
    assert(buckets[bucket] != NULL);
    assert(separate_chaining_search(buckets, 5, 6));
    assert(separate_chaining_delete(buckets, 5, 6));
    puts("Hash step regression tests passed.");
    return 0;
}
