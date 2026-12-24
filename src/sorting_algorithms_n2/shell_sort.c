#include "array.h"
#include "safe_input.h"
#include "sorting_algorithms_n2.h"
#include "sorting_visualizer.h"
#include <stdio.h>
#include <time.h>

void shell_sort(int arr[], int length_of_array)
{
    for (int gap = length_of_array / 2; gap > 0; gap /= 2)
    {
        for (int i = gap; i < length_of_array; i++)
        {
            int temp = arr[i];
            int j;
            visualize_sort(arr, length_of_array, i, -1, -1,
                           "Shell Sort: Selecting element for insertion");
            for (j = i; j >= gap; j -= gap)
            {
                if (arr[j - gap] <= temp)
                    break;
                visualize_sort(arr, length_of_array, j, j - gap, -1,
                               "Shell Sort: Shifting elements");
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
            visualize_sort(arr, length_of_array, j, -1, -1, "Shell Sort: Inserting element");
        }
    }
}
