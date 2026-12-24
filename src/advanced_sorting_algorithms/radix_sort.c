#include "advanced_sorting.h"
#include "safe_input.h"
#include "sorting_visualizer.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int get_max(int arr[], int n)
{
    int max = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}

static void radix_counting_sort(int arr[], int n, int exp)
{
    int* output = malloc(sizeof(int) * n);
    if (output == NULL)
    {
        return;
    }
    int count[10] = {0};

    for (int i = 0; i < n; i++)
    {
        int digit = abs((arr[i] / exp) % 10);
        count[digit]++;
    }

    for (int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        int digit = abs((arr[i] / exp) % 10);
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

    for (int i = 0; i < n; i++)
    {
        arr[i] = output[i];
        visualize_sort(arr, n, i, -1, -1, "Radix Sort: Copying elements back after digit-sorting");
    }

    free(output);
}

void radix_sort(int arr[], int n)
{
    if (n <= 1)
    {
        return;
    }

    int* neg = malloc(sizeof(int) * n);
    int* pos = malloc(sizeof(int) * n);
    if (!neg || !pos)
    {
        if (neg)
            free(neg);
        if (pos)
            free(pos);
        return;
    }

    int neg_cnt = 0, pos_cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < 0)
        {
            neg[neg_cnt++] = -arr[i];
        }
        else
        {
            pos[pos_cnt++] = arr[i];
        }
    }

    if (neg_cnt > 0)
    {
        int max_neg = get_max(neg, neg_cnt);
        for (int exp = 1; max_neg / exp > 0; exp *= 10)
        {
            radix_counting_sort(neg, neg_cnt, exp);
        }
    }

    if (pos_cnt > 0)
    {
        int max_pos = get_max(pos, pos_cnt);
        for (int exp = 1; max_pos / exp > 0; exp *= 10)
        {
            radix_counting_sort(pos, pos_cnt, exp);
        }
    }

    for (int i = 0; i < neg_cnt; i++)
    {
        arr[i] = -neg[neg_cnt - 1 - i];
        visualize_sort(arr, n, i, -1, -1, "Radix Sort: Restoring negative elements");
    }

    for (int i = 0; i < pos_cnt; i++)
    {
        arr[neg_cnt + i] = pos[i];
        visualize_sort(arr, n, neg_cnt + i, -1, -1, "Radix Sort: Restoring positive elements");
    }

    free(neg);
    free(pos);
}
