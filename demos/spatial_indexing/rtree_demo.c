#include "display_header.h"
#include "rtree.h"
#include "safe_input.h"
#include "spatial_indexing_demo.h"
#include <stdio.h>
#include <stdlib.h>

#define RTREE_DEMO_MIN_COORD (-100.0)
#define RTREE_DEMO_MAX_COORD 100.0
#define RTREE_DEMO_MAX_BOXES 10

static int rtree_demo_read_mbr(MBR* box, const char* label)
{
    while (1)
    {
        printf("\n%s\n", label);
        int status = safe_input_double(&box->min_x, "enter minimum x (-100 to 100, '-1' to exit): ",
                                       RTREE_DEMO_MIN_COORD, RTREE_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(&box->min_y, "enter minimum y (-100 to 100, '-1' to exit): ",
                                   RTREE_DEMO_MIN_COORD, RTREE_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(&box->max_x, "enter maximum x (-100 to 100, '-1' to exit): ",
                                   RTREE_DEMO_MIN_COORD, RTREE_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(&box->max_y, "enter maximum y (-100 to 100, '-1' to exit): ",
                                   RTREE_DEMO_MIN_COORD, RTREE_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }

        if (box->min_x > box->max_x || box->min_y > box->max_y)
        {
            printf("Invalid box: minimum coordinates must be <= maximum coordinates. Try again.\n");
            continue;
        }

        return 1;
    }
}

void rtree_demo(void)
{
    display_header("R-Tree (Spatial Bounding Box Index)");

    int box_count;
    int status = safe_input_int(
        &box_count, "\nEnter number of bounding boxes to insert (1 to 10, '-1' to exit): ", 1,
        RTREE_DEMO_MAX_BOXES);
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting R-Tree demo...\n");
        }
        return;
    }

    RTree* tree = rtree_create(4, 2);
    if (!tree)
    {
        printf("Failed to initialize R-Tree.\n");
        return;
    }

    for (int i = 0; i < box_count; i++)
    {
        char label[64];
        snprintf(label, sizeof(label), "Bounding box %d of %d", i + 1, box_count);

        MBR box;
        status = rtree_demo_read_mbr(&box, label);
        if (status != 1)
        {
            if (status == INPUT_EXIT_SIGNAL)
            {
                printf("\nExiting R-Tree demo...\n");
            }
            rtree_free(tree);
            return;
        }

        if (rtree_insert(tree, box, NULL))
        {
            printf(" -> Inserted MBR Min(%g, %g) Max(%g, %g)\n", box.min_x, box.min_y, box.max_x,
                   box.max_y);
        }
        else
        {
            printf(" -> Failed to insert MBR Min(%g, %g) Max(%g, %g)\n", box.min_x, box.min_y,
                   box.max_x, box.max_y);
        }
    }
    printf("\nTotal items indexed: %zu\n", tree->total_items);

    MBR search_query;
    status = rtree_demo_read_mbr(&search_query, "Spatial Intersects Query");
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting R-Tree demo...\n");
        }
        rtree_free(tree);
        return;
    }

    RTreeItem* results = NULL;
    size_t count = rtree_search_mbr(tree, search_query, &results);
    printf("Query MBR [%g, %g] x [%g, %g] found %zu MBR(s):\n", search_query.min_x,
           search_query.max_x, search_query.min_y, search_query.max_y, count);
    for (size_t i = 0; i < count; i++)
    {
        printf(" -> MBR %zu: Min(%g, %g) Max(%g, %g)\n", i + 1, results[i].mbr.min_x,
               results[i].mbr.min_y, results[i].mbr.max_x, results[i].mbr.max_y);
    }

    free(results);
    rtree_free(tree);

    printf("\nPress ENTER to return to the Spatial Indexing menu...");
    fflush(stdout);
    press_enter_to_continue();
}
