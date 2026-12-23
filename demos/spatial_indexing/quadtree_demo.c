#include "display_header.h"
#include "quadtree.h"
#include "safe_input.h"
#include "spatial_indexing_demo.h"
#include <stdio.h>
#include <stdlib.h>

#define QUAD_DEMO_MIN_COORD (-100.0)
#define QUAD_DEMO_MAX_COORD 100.0
#define QUAD_DEMO_MAX_POINTS 10

static int quad_demo_read_point(double* x, double* y)
{
    int status = safe_input_double(x, "enter x coordinate (-100 to 100, '-1' to exit): ",
                                   QUAD_DEMO_MIN_COORD, QUAD_DEMO_MAX_COORD);
    if (status != 1)
    {
        return status;
    }

    return safe_input_double(y, "enter y coordinate (-100 to 100, '-1' to exit): ",
                             QUAD_DEMO_MIN_COORD, QUAD_DEMO_MAX_COORD);
}

static int quad_demo_read_range(Rect* range)
{
    while (1)
    {
        double min_x;
        double min_y;
        double max_x;
        double max_y;
        int status = safe_input_double(
            &min_x, "\nenter query minimum x (-100 to 100, '-1' to exit): ", QUAD_DEMO_MIN_COORD,
            QUAD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(&min_y, "enter query minimum y (-100 to 100, '-1' to exit): ",
                                   QUAD_DEMO_MIN_COORD, QUAD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(&max_x, "enter query maximum x (-100 to 100, '-1' to exit): ",
                                   QUAD_DEMO_MIN_COORD, QUAD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }
        status = safe_input_double(&max_y, "enter query maximum y (-100 to 100, '-1' to exit): ",
                                   QUAD_DEMO_MIN_COORD, QUAD_DEMO_MAX_COORD);
        if (status != 1)
        {
            return status;
        }

        if (min_x > max_x || min_y > max_y)
        {
            printf(
                "Invalid range: minimum coordinates must be <= maximum coordinates. Try again.\n");
            continue;
        }

        range->x = (min_x + max_x) / 2.0;
        range->y = (min_y + max_y) / 2.0;
        range->width = (max_x - min_x) / 2.0;
        range->height = (max_y - min_y) / 2.0;
        return 1;
    }
}

void quadtree_demo(void)
{
    display_header("QuadTree (2D Spatial Region Partitioning)");

    printf("World boundary: x and y from -100 to 100.\n");

    int point_count;
    int status = safe_input_int(&point_count,
                                "\nEnter number of points to insert (1 to 10, '-1' to exit): ", 1,
                                QUAD_DEMO_MAX_POINTS);
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting QuadTree demo...\n");
        }
        return;
    }

    Rect boundary = {0.0, 0.0, 100.0, 100.0};
    QuadTree* tree = quadtree_create(boundary, 2);
    if (!tree)
    {
        printf("Failed to initialize QuadTree.\n");
        return;
    }

    for (int i = 0; i < point_count; i++)
    {
        double x;
        double y;
        printf("\nPoint %d of %d\n", i + 1, point_count);
        status = quad_demo_read_point(&x, &y);
        if (status != 1)
        {
            if (status == INPUT_EXIT_SIGNAL)
            {
                printf("\nExiting QuadTree demo...\n");
            }
            quadtree_free(tree);
            return;
        }

        if (quadtree_insert(tree, x, y, NULL))
        {
            printf(" -> Inserted point (%g, %g)\n", x, y);
        }
        else
        {
            printf(" -> Failed to insert point (%g, %g)\n", x, y);
        }
    }
    printf("\nTotal points indexed: %zu (root divided: %s)\n", tree->total_points,
           tree->root->divided ? "YES" : "NO");

    Rect query_range;
    printf("\nRange Query\n");
    status = quad_demo_read_range(&query_range);
    if (status != 1)
    {
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting QuadTree demo...\n");
        }
        quadtree_free(tree);
        return;
    }

    QuadPoint* results = NULL;
    size_t count = quadtree_query_range(tree, query_range, &results);
    printf("Query box [%g, %g] x [%g, %g] found %zu point(s):\n", query_range.x - query_range.width,
           query_range.x + query_range.width, query_range.y - query_range.height,
           query_range.y + query_range.height, count);
    for (size_t i = 0; i < count; i++)
    {
        printf(" -> Point %zu: (%g, %g)\n", i + 1, results[i].x, results[i].y);
    }

    free(results);
    quadtree_free(tree);

    printf("\nPress ENTER to return to the Spatial Indexing menu...");
    fflush(stdout);
    press_enter_to_continue();
}
