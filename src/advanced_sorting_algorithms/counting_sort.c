#include "advanced_sorting.h"
#include "safe_input.h"
#include "sorting_visualizer.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void counting_sort(int arr[], int n)
{
    if (arr == NULL || n <= 1)
    {
        return;
    }

    int min_val = arr[0];
    int max_val = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }

    if (min_val == max_val)
    {
        return;
    }

    long long range_ll = (long long)max_val - min_val + 1;
    if (range_ll <= 0 || range_ll > 100000000)
    {
        return;
    }

    size_t range = (size_t)range_ll;
    int* count = (int*)calloc(range, sizeof(int));
    if (count == NULL)
    {
        return;
    }

    int* output = (int*)malloc((size_t)n * sizeof(int));
    if (output == NULL)
    {
        free(count);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        count[arr[i] - min_val]++;
    }

    for (size_t i = 1; i < range; i++)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        output[count[arr[i] - min_val] - 1] = arr[i];
        count[arr[i] - min_val]--;
    }

    for (int i = 0; i < n; i++)
    {
        arr[i] = output[i];
        visualize_sort(arr, n, i, -1, -1, "Counting Sort: Copying sorted elements back");
    }

    free(output);
    free(count);
}
