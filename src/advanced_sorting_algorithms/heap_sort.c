#include "advanced_sorting.h"
#include "array.h"
#include "priority_queue.h"
#include "safe_input.h"
#include "sorting_visualizer.h"
#include <stdio.h>
#include <time.h>

void heap_sort(int arr[], int n)
{
    if (n <= 1)
        return;

    priority_queue* pq = pq_init(MIN_HEAP);
    if (pq == NULL)
    {
        return;
    }

    int inserted = 0;
    for (int i = 0; i < n; i++)
    {
        visualize_sort(arr, n, i, -1, -1, "Heap Sort: Inserting elements into Min-Heap");
        if (insert(pq, arr[i]) == 0) // heap full
            break;
        inserted++;
    }

    for (int i = 0; i < inserted; i++)
    {
        extractTop(pq, &arr[i]); // min first -> ascending order
        visualize_sort(arr, n, i, -1, -1, "Heap Sort: Extracting min elements back to array");
    }

    destroy_pq(pq);
}
