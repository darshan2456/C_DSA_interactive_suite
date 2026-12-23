#include "display_header.h"
#include "kd_tree.h"
#include "safe_input.h"
#include "spatial_indexing_demo.h"
#include <stdio.h>
#include <stdlib.h>

#define KD_DEMO_MIN_COORD (-100.0)
#define KD_DEMO_MAX_COORD 100.0
#define KD_DEMO_MAX_POINTS 10

static int kd_demo_read_point(double* x, double* y)
{
    int status =
        safe_input_double(x, "enter x coordinate (-100 to 100, '-1' to exit): ", KD_DEMO_MIN_COORD,
                          KD_DEMO_MAX_COORD);
    if (status != 1)
    {
        return status;
    }

    return safe_input_double(y,
                             "enter y coordinate (-100 to 100, '-1' to exit): ", KD_DEMO_MIN_COORD,
                             KD_DEMO_MAX_COORD);
}

static int kd_demo_read_range(double* min_x, double* min_y, double* max_x, double* max_y)
{
    while (1)
    {
        int status = safe_input_double(
            min_x, "\nenter range minimum x (-100 to 100, '-1' to exit): ", KD_DEMO_MIN_COORD,
            KD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(min_y, "enter range minimum y (-100 to 100, '-1' to exit): ",
                                   KD_DEMO_MIN_COORD, KD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(max_x, "enter range maximum x (-100 to 100, '-1' to exit): ",
                                   KD_DEMO_MIN_COORD, KD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(max_y, "enter range maximum y (-100 to 100, '-1' to exit): ",
                                   KD_DEMO_MIN_COORD, KD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }

        if (*min_x > *max_x || *min_y > *max_y)
        {
            printf(
                "Invalid range: minimum coordinates must be <= maximum coordinates. Try again.\n");
            continue;
        }

        return 1;
    }
}

void kd_tree_demo(void)
{
    display_header("k-d Tree (Multi-Dimensional Index & k-NN)");

    int point_count;
    int status = safe_input_int(
        &point_count, "\nEnter number of 2D points to insert (1 to 10, '-1' to exit): ", 1,
        KD_DEMO_MAX_POINTS);
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting k-d Tree demo...\n");
        }
        return;
    }

    KDTree* tree = kdtree_create(2);
    if (!tree)
    {
        printf("Failed to initialize k-d Tree.\n");
        return;
    }

    for (int i = 0; i < point_count; i++)
    {
        double point[2];
        printf("\nPoint %d of %d\n", i + 1, point_count);
        status = kd_demo_read_point(&point[0], &point[1]);
        if (status != 1)
        {
            if (status == INPUT_EXIT_SIGNAL)
            {
                printf("\nExiting k-d Tree demo...\n");
            }
            kdtree_free(tree);
            return;
        }

        if (kdtree_insert(tree, point, NULL))
        {
            printf(" -> Inserted point (%g, %g)\n", point[0], point[1]);
        }
        else
        {
            printf(" -> Failed to insert point (%g, %g)\n", point[0], point[1]);
        }
    }
    printf("\nTotal points indexed: %zu\n", tree->count);

    double query[2];
    printf("\nNearest Neighbor Query\n");
    status = kd_demo_read_point(&query[0], &query[1]);
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting k-d Tree demo...\n");
        }
        kdtree_free(tree);
        return;
    }

    double dist = 0.0;
    KDNode* nn = kdtree_nearest_neighbor(tree, query, &dist);
    if (nn)
    {
        printf(" -> Query Point    : (%g, %g)\n", query[0], query[1]);
        printf(" -> Nearest Found  : (%g, %g)\n", nn->point[0], nn->point[1]);
        printf(" -> Euclidean Dist : %.4f\n", dist);
    }
    else
    {
        printf(" -> No nearest neighbor found (tree is empty).\n");
    }

    double min_pt[2];
    double max_pt[2];
    printf("\nRange Search\n");
    status = kd_demo_read_range(&min_pt[0], &min_pt[1], &max_pt[0], &max_pt[1]);
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting k-d Tree demo...\n");
        }
        kdtree_free(tree);
        return;
    }

    KDNode** range_res = NULL;
    size_t count = kdtree_range_search(tree, min_pt, max_pt, &range_res);
    printf("Range [%g, %g] x [%g, %g] found %zu point(s):\n", min_pt[0], max_pt[0], min_pt[1],
           max_pt[1], count);
    for (size_t i = 0; i < count; i++)
    {
        printf(" -> Point %zu: (%g, %g)\n", i + 1, range_res[i]->point[0], range_res[i]->point[1]);
    }

    free(range_res);
    kdtree_free(tree);

    printf("\nPress ENTER to return to the Spatial Indexing menu...");
    fflush(stdout);
    press_enter_to_continue();
}
