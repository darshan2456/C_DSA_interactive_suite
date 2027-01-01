#include <ctype.h>
#include <string.h>

#ifndef WITHOUT_NCURSES
#include <ncurses.h>
#else
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
typedef void WINDOW;
#define stdscr NULL
#define A_BOLD 0
#define FALSE 0
#define TRUE 1
#endif

#include "advanced_graph_algorithms.h"
#include "advanced_heaps.h"
#include "advanced_sorting.h"
#include "algorithm_search.h"
#include "array.h"
#include "backtracking.h"
#include "benchmark.h"
#include "bigo_verifier.h"
#include "bit_manipulation.h"
#include "cache.h"
#include "compression.h"
#include "config.h"
#include "cross_platform_timer.h"
#include "dcll.h"
#include "display_header.h"
#include "dll.h"
#include "dynamic_programming.h"
#include "error_correction_algorithms.h"
#include "expression.h"
#include "file_exporter.h"
#include "fuzzer.h"
#include "graph_traversals.h"
#include "hash.h"
#include "job_scheduling.h"
#include "memory_inspector.h"
#include "priority_queue.h"
#include "process_synchronization.h"
#include "queue.h"
#include "safe_input.h"
#include "scll.h"
#include "searching_algorithms.h"
#include "serialization_demo.h"
#include "sll.h"
#include "sorting_algorithms_n2.h"
#include "spatial_indexing_demo.h"
#include "stack.h"
#include "step_debugger.h"
#include "string_algorithms.h"
#include "trees.h"
#include "tui.h"

/* ── types ──────────────────────────────────────────────────────────────────── */
void bloom_filter_demo(void);
void count_min_sketch_demo(void);
void hyperloglog_demo(void);
typedef void (*demo_fn)(void);

// for non void return type demos
static void linear_search_demo_wrapper(void)
{
    (void)linear_search_demo();
}
static void binary_search_demo_wrapper(void)
{
    (void)binary_search_demo();
}
static void fibonacci_search_demo_wrapper(void)
{
    (void)fibonacci_search_demo();
}

static void run_benchmark_with_prompt(void (*benchmark_fn)(int), const char* category_name)
{
    int n;
    while (1)
    {
        char prompt[128];
        snprintf(prompt, sizeof(prompt),
                 "\nEnter input size N for %s (between 10 and 100000), enter '-1' to exit: ",
                 category_name);
        int status = safe_input_int(&n, prompt, 10, 100000);
        if (status == INPUT_EXIT_SIGNAL)
        {
            return;
        }
        if (status == 0)
        {
            continue;
        }
        break;
    }
    benchmark_fn(n);
}

static void run_sorting_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_sorting_benchmark, "Sorting");
}
static void run_searching_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_searching_benchmark, "Searching");
}
static void run_graphs_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_graphs_benchmark, "Graphs");
}
static void run_flow_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_flow_benchmark, "Maximum Flow");
}
static void run_mst_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_mst_benchmark, "MST");
}
static void run_scheduling_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_scheduling_benchmark, "Scheduling");
}
static void run_strings_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_strings_benchmark, "Strings");
}
static void run_dp_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_dp_benchmark, "Dynamic Programming");
}
static void run_hashing_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_hashing_benchmark, "Hashing");
}
static void run_trees_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_trees_benchmark, "Trees");
}
static void run_backtracking_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_backtracking_benchmark, "Backtracking");
}
static void run_heaps_benchmark_wrapper(void)
{
    run_benchmark_with_prompt(run_heaps_benchmark, "Advanced Heaps");
}

typedef struct
{
    const char* name;
    demo_fn fn;
    int is_folder; /* 1 = category header, 0 = runnable item */
    int expanded;  /* folders only */
    int depth;     /* 0 = root folder, 1 = item */
} Entry;

/* ── registry ───────────────────────────────────────────────────────────────── */
/*
 * Add new demos here — one line per entry.
 * is_folder=1 → category header (fn=NULL, expanded starts at 1)
 * is_folder=0 → runnable item   (fn=pointer to demo)
 */
static Entry ENTRIES[] = {
    /* name                    fn          folder  expanded  depth */
    {"Data Structures", NULL, 1, 0, 0},
    {"Linear Data Structures", NULL, 1, 0, 1},
    {"Singly Linked List", sll_demo, 0, 0, 2},
    {"Doubly Linked List", dll_demo, 0, 0, 2},
    {"Array", array_demo, 0, 0, 2},
    {"Priority Queue", priority_queue_demo, 0, 0, 2},
    {"Linear Queue", simple_queue_demo, 0, 0, 2},
    {"Stack", stack_demo, 0, 0, 2},
    {"Circular Data Structures", NULL, 1, 0, 1},
    {"Circular Queue", circular_queue_demo, 0, 0, 2},
    {"Singly Circular Linked List", scll_demo, 0, 0, 2},
    {"Doubly Circular Linked List", dcll_demo, 0, 0, 2},
    {"Double-ended Queue", deque_demo, 0, 0, 2},

    {"Backtracking", NULL, 1, 0, 0},
    {"N queens", n_queens_demo, 0, 0, 1},
    {"Sudoku", sudoku_demo, 0, 0, 1},
    {"Rat in a Maze", rat_in_maze_demo, 0, 0, 1},
    {"Graph Coloring", graph_coloring_demo, 0, 0, 1},
    {"Knights Tour", knights_tour_demo, 0, 0, 1},

    {"Dynamic Programming", NULL, 1, 0, 0},
    {"Knapsack", knapsack_demo, 0, 0, 1},
    {"lcs", lcs_demo, 0, 0, 1},
    {"fibonacci", fibonacci_demo, 0, 0, 1},
    {"matrix Chain", mcm_demo, 0, 0, 1},
    {"Edit Distance", edit_distance_demo, 0, 0, 1},
    {"Coin Change", coin_change_demo, 0, 0, 1},
    {"Travelling Salesperson Problem", tsp_demo, 0, 0, 1},

    {"trees", NULL, 1, 0, 0},
    {"Binary Search Tree", binary_search_tree_demo, 0, 0, 1},
    {"AVL Tree", avl_demo, 0, 0, 1},
    {"Threaded Binary Tree", TBT_demo, 0, 0, 1},
    {"Trie", trie_demo, 0, 0, 1},
    {"B-Tree", btree_demo, 0, 0, 1},
    {"B+ Tree", bplus_tree_demo, 0, 0, 1},
    {"Segment Tree", segment_tree_demo, 0, 0, 1},
    {"Fenwick Tree (BIT)", fenwick_tree_demo, 0, 0, 1},
    {"Splay Tree", splay_tree_demo, 0, 0, 1},
    {"Red-Black Tree", red_black_tree_demo, 0, 0, 1},

    {"Sorting Algorithms", NULL, 1, 0, 0},
    {"O(N^2) Family", NULL, 1, 0, 1},
    {"Bubble Sort", bubble_sort_optimized_demo, 0, 0, 2}, /* add fn when known */
    {"Cocktail Shaker Sort", cocktail_shaker_sort_demo, 0, 0, 2},
    {"Selection Sort", selection_sort_demo, 0, 0, 2},
    {"Insertion Sort", insertion_sort_demo, 0, 0, 2},
    {"Shell Sort", shell_sort_demo, 0, 0, 2},
    {"Advanced Family", NULL, 1, 0, 1},
    {"Quick Sort", quicksort_demo, 0, 0, 2},
    {"Merge Sort", merge_sort_demo, 0, 0, 2},
    {"Heap Sort", heap_sort_demo, 0, 0, 2},
    {"Radix Sort", radix_sort_demo, 0, 0, 2},
    {"Bucket Sort", bucket_sort_demo, 0, 0, 2},

    {"searching_algorithms", NULL, 1, 0, 0},
    {"Linear Search", linear_search_demo_wrapper, 0, 0, 1},
    {"Binary Search", binary_search_demo_wrapper, 0, 0, 1},
    {"Binary Search (Recursive)", binary_search_recursive_demo, 0, 0, 1},
    {"Interpolation Search", interpolation_search_demo, 0, 0, 1},
    {"Jump Search", jump_search_demo, 0, 0, 1},
    {"Fibonacci Search", fibonacci_search_demo_wrapper, 0, 0, 1},

    {"Graph Algorithms", NULL, 1, 0, 0},
    {"Graph Traversals", NULL, 1, 0, 1},
    {"BFS", bfs_demo, 0, 0, 2},
    {"DFS", dfs_demo, 0, 0, 2},
    {"Dijkstra", dijkstra_demo, 0, 0, 2},
    {"A*", astar_demo, 0, 0, 2},
    {"Greedy BFS", greedy_best_first_search_demo, 0, 0, 2},
    {"Bellman-Ford", bellman_ford_demo, 0, 0, 2},
    {"Topological Sort", topological_sort_demo, 0, 0, 2},
    {"Visualize Graph", visualize_graph_demo, 0, 0, 2},
    {"Kruskal MST", kruskal_demo, 0, 0, 2},
    {"Prim MST", prim_demo, 0, 0, 2},
    {"Floyd-Warshall", floyd_warshall_demo, 0, 0, 2},
    {"Advanced Graph Algorithms", NULL, 1, 0, 1},
    {"Tarjan's SCC", tarjan_scc_demo, 0, 0, 2},
    {"Kosaraju's SCC", kosaraju_scc_demo, 0, 0, 2},
    {"Ford-Fulkerson Max Flow", ford_fulkerson_demo, 0, 0, 2},
    {"Edmonds-Karp Max Flow", edmonds_karp_demo, 0, 0, 2},
    {"Dinic's Max Flow", dinic_demo, 0, 0, 2},
    {"Bipartite Matching (Dinic)", dinic_bipartite_matching_demo, 0, 0, 2},
    {"Bipartite Matching (Hopcroft-Karp)", hopcroft_karp_demo, 0, 0, 2},
    {"Eulerian Path", eulerian_path_demo, 0, 0, 2},
    {"Articulation Points", articulation_points_demo, 0, 0, 2},
    {"Bridges Analysis", bridges_demo, 0, 0, 2},
    {"Network Simulator", network_vulnerability_demo, 0, 0, 2},

    {"advanced_heaps", NULL, 1, 0, 0},
    {"Binomial Heap", run_binomial_demo, 0, 0, 1},
    {"Fibonacci Heap", run_fibonacci_demo, 0, 0, 1},
    {"Leftist Heap", run_leftist_demo, 0, 0, 1},
    {"Skew Heap", run_skew_demo, 0, 0, 1},
    {"Min-Max Heap", run_min_max_demo, 0, 0, 1},
    {"d-Ary Heap", run_dary_demo, 0, 0, 1},
    {"Treap", run_treap_demo, 0, 0, 1},

    {"Cache Replacement Simulator", NULL, 1, 0, 0},
    {"Cache Replacement Simulator", cache_simulator_demo, 0, 0, 1},

    {"hashing", NULL, 1, 0, 0},
    {"Linear Probing", linear_probing_demo, 0, 0, 1},
    {"Separate Chaining", separate_chaining_demo, 0, 0, 1},
    {"Double Hashing", double_hashing_demo, 0, 0, 1},
    {"Quadratic Probing", quadratic_probing_demo, 0, 0, 1},

    {"expression_evaluation", NULL, 1, 0, 0},
    {"Infix to Postfix", infix_to_postfix_demo, 0, 0, 1},
    {"Postfix Evaluation", postfix_evaluation_demo, 0, 0, 1},
    {"Parentheses Checker", parantheses_checker_demo, 0, 0, 1},
    {"Infix to Prefix", infix_to_prefix_demo, 0, 0, 1},

    {"error_correction_algorithms", NULL, 1, 0, 0},
    {"Adler-32 Checksum", adler32_demo, 0, 0, 1},
    {"Checksum (Sender)", checksum_demo, 0, 0, 1},
    {"Checksum (Receiver)", checksum_receiver_demo, 0, 0, 1},
    {"CRC (Sender)", crc_demo, 0, 0, 1},
    {"CRC (Receiver)", crc_receiver_demo, 0, 0, 1},
    {"LRC (Sender)", lrc_demo, 0, 0, 1},
    {"LRC (Receiver)", lrc_receiver_demo, 0, 0, 1},
    {"VRC (Sender)", vrc_demo, 0, 0, 1},
    {"VRC (Receiver)", vrc_receiver_demo, 0, 0, 1},
    {"Parity Bit", parity_bit_demo, 0, 0, 1},
    {"Hamming Code (Sender)", hamming_demo, 0, 0, 1},
    {"Hamming Code (Receiver)", hamming_receiver_demo, 0, 0, 1},

    {"job_scheduling", NULL, 1, 0, 0},
    {"FCFS", fcfs_demo, 0, 0, 1},
    {"SJF", sjf_demo, 0, 0, 1},
    {"SRTF", srtf_demo, 0, 0, 1},
    {"Priority (Non-Preemptive)", priority_scheduling_demo, 0, 0, 1},
    {"Preemptive Priority", preemptive_priority_demo, 0, 0, 1},
    {"Round Robin", round_robin_demo, 0, 0, 1},

    {"process_synchronization", NULL, 1, 0, 0},
    {"Producer-Consumer", producer_consumer_demo, 0, 0, 1},
    {"Dining Philosophers", dining_philosophers_demo, 0, 0, 1},
    {"Peterson's Algorithm", petersons_algorithm_demo, 0, 0, 1},

    {"string_algorithms", NULL, 1, 0, 0},
    {"Naive String Matching", naive_string_matching_demo, 0, 0, 1},
    {"KMP Search", kmp_demo, 0, 0, 1},
    {"Rabin-Karp Search", rabin_karp_demo, 0, 0, 1},
    {"Boyer-Moore Search", boyer_moore_demo, 0, 0, 1},
    {"Suffix Array & Kasai's LCP", suffix_array_demo, 0, 0, 1},
    {"String Compression", compression_demo, 0, 0, 1},

    {"Bit Manipulation", NULL, 1, 0, 0},
    {"Bit Manipulation Demo", bit_manipulation_demo, 0, 0, 1},

    {"Probabilistic Data Structures", NULL, 1, 0, 0},
    {"Bloom Filter", bloom_filter_demo, 0, 0, 1},
    {"Count-Min Sketch", count_min_sketch_demo, 0, 0, 1},
    {"HyperLogLog", hyperloglog_demo, 0, 0, 1},

    {"Spatial Indexing", NULL, 1, 0, 0},
    {"k-d Tree", kd_tree_demo, 0, 0, 1},
    {"QuadTree", quadtree_demo, 0, 0, 1},
    {"R-Tree", rtree_demo, 0, 0, 1},

    {"Interactive Algorithm Quick-Search", run_algorithm_search_menu, 0, 0, 0},

    {"Developer Utilities", NULL, 1, 0, 0},
    {"algorithm_benchmarks", NULL, 1, 0, 1},
    {"Sorting Benchmarks", run_sorting_benchmark_wrapper, 0, 0, 2},
    {"Searching Benchmarks", run_searching_benchmark_wrapper, 0, 0, 2},
    {"Graphs Shortest Path", run_graphs_benchmark_wrapper, 0, 0, 2},
    {"Network Flow Benchmark", run_flow_benchmark_wrapper, 0, 0, 2},
    {"MST Benchmarks", run_mst_benchmark_wrapper, 0, 0, 2},
    {"Job Scheduling", run_scheduling_benchmark_wrapper, 0, 0, 2},
    {"String Matching", run_strings_benchmark_wrapper, 0, 0, 2},
    {"Dynamic Programming", run_dp_benchmark_wrapper, 0, 0, 2},
    {"Hash Map Resolution", run_hashing_benchmark_wrapper, 0, 0, 2},
    {"Trees Lookups", run_trees_benchmark_wrapper, 0, 0, 2},
    {"Backtracking", run_backtracking_benchmark_wrapper, 0, 0, 2},
    {"Advanced Heaps Benchmark", run_heaps_benchmark_wrapper, 0, 0, 2},

    {"Algorithm Step Debugger", debugger_demo, 0, 0, 1},
    {"Memory Layout Inspector", memory_inspector_demo, 0, 0, 1},
    {"Stochastic Fuzz Testing", fuzzer_demo, 0, 0, 1},
    {"Empirical Big-O Verifier", bigo_verifier_demo, 0, 0, 1},
    {"Standalone File Exporter", file_exporter_demo, 0, 0, 1},
    {"State Serialization Engine", serialization_demo, 0, 0, 1},
    {"System Settings (Animation Speed)", settings_menu_demo, 0, 0, 1},
};

static const int ENTRY_COUNT = sizeof(ENTRIES) / sizeof(ENTRIES[0]);

/* ── state ──────────────────────────────────────────────────────────────────── */
typedef enum
{
    PANE_NAV,
    PANE_VIZ
} ActivePane;

typedef struct
{
    int nav_cursor;        /* index into visible list   */
    ActivePane active;     /* which pane has focus      */
    char last_ran[64];     /* name of last run demo     */
    int demo_ran;          /* 1 if a demo has been run  */
    char search_query[64]; /* live search filter string */
    int searching;         /* 1 if search input active  */
} State;

/* ── visible list ───────────────────────────────────────────────────────────── */
static int ci_strstr(const char* haystack, const char* needle)
{
    if (!needle || !*needle)
        return 1;
    if (!haystack)
        return 0;
    for (; *haystack; haystack++)
    {
        const char *h = haystack, *n = needle;
        while (*h && *n && (tolower((unsigned char)*h) == tolower((unsigned char)*n)))
        {
            h++;
            n++;
        }
        if (!*n)
            return 1;
    }
    return 0;
}

/* find parent folder of entry at index */
static int find_parent(int idx)
{
    int current_depth = ENTRIES[idx].depth;
    for (int i = idx - 1; i >= 0; i--)
    {
        if (ENTRIES[i].is_folder && ENTRIES[i].depth < current_depth)
            return i;
    }
    return -1;
}

/* recursively check if parent folders are expanded */
static int is_visible(int idx)
{
    int parent = find_parent(idx);
    while (parent >= 0)
    {
        if (!ENTRIES[parent].expanded)
            return 0;
        parent = find_parent(parent);
    }
    return 1;
}

/* ── visible list ───────────────────────────────────────────────────────────── */
/* builds a flat visible list respecting folder expanded state and search filter */
static int build_visible(int* visible, int max, const char* query)
{
    int count = 0;
    int has_query = (query != NULL && query[0] != '\0');

    for (int i = 0; i < ENTRY_COUNT && count < max; i++)
    {
        if (has_query)
        {
            if (!ENTRIES[i].is_folder && ci_strstr(ENTRIES[i].name, query))
            {
                visible[count++] = i;
            }
        }
        else if (is_visible(i))
        {
            visible[count++] = i;
        }
    }
    return count;
}

/* ── colors ─────────────────────────────────────────────────────────────────── */
#define COL_TITLE 1
#define COL_FOLDER 2
#define COL_ITEM 3
#define COL_SELECT 4
#define COL_BORDER 5
#define COL_VIZPANE 6
#define COL_STATUS 7
#define COL_GREEN 8
#define COL_RED 9

#ifndef WITHOUT_NCURSES
static void init_colors(void)
{
    if (!has_colors())
        return;
    start_color();
    use_default_colors();

    init_pair(COL_TITLE, COLOR_CYAN, -1);
    init_pair(COL_FOLDER, COLOR_YELLOW, -1);
    init_pair(COL_ITEM, COLOR_WHITE, -1);
    init_pair(COL_SELECT, COLOR_BLACK, COLOR_CYAN);
    init_pair(COL_BORDER, COLOR_BLUE, -1);
    init_pair(COL_VIZPANE, COLOR_GREEN, -1);
    init_pair(COL_STATUS, COLOR_BLACK, COLOR_BLUE);
    init_pair(COL_GREEN, COLOR_GREEN, -1);
    init_pair(COL_RED, COLOR_RED, -1);
}

/* ── draw helpers ───────────────────────────────────────────────────────────── */
static void draw_border(WINDOW* win, const char* title, int color)
{
    wattron(win, COLOR_PAIR(color) | A_BOLD);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " %s ", title);
    wattroff(win, COLOR_PAIR(color) | A_BOLD);
}

static void draw_nav(WINDOW* nav, int* visible, int vis_count, int cursor, int active)
{
    int rows, cols;
    getmaxyx(nav, rows, cols);
    werase(nav);

    draw_border(nav, "Navigator", active ? COL_SELECT : COL_BORDER);

    /* scroll offset — keep cursor visible */
    int max_rows = rows - 2;
    int scroll = 0;
    if (cursor >= max_rows)
        scroll = cursor - max_rows + 1;

    for (int i = 0; i < max_rows && (i + scroll) < vis_count; i++)
    {
        int ei = visible[i + scroll];
        Entry* e = &ENTRIES[ei];
        int row = i + 1;
        int col = 2;

        if (i + scroll == cursor)
        {
            wattron(nav, COLOR_PAIR(COL_SELECT) | A_BOLD);
        }
        else if (e->is_folder)
        {
            wattron(nav, COLOR_PAIR(COL_FOLDER) | A_BOLD);
        }
        else
        {
            wattron(nav, COLOR_PAIR(COL_ITEM));
        }

        wmove(nav, row, col);
        wclrtoeol(nav);

        int indent = e->depth * 2;
        if (e->is_folder)
        {
            mvwprintw(nav, row, col + indent, "%s %s", e->expanded ? "v" : ">", e->name);
        }
        else
        {
            mvwprintw(nav, row, col + indent, "  %s", e->name);
        }

        if (i + scroll == cursor)
        {
            wattroff(nav, COLOR_PAIR(COL_SELECT) | A_BOLD);
        }
        else if (e->is_folder)
        {
            wattroff(nav, COLOR_PAIR(COL_FOLDER) | A_BOLD);
        }
        else
        {
            wattroff(nav, COLOR_PAIR(COL_ITEM));
        }

        (void)cols;
    }

    wrefresh(nav);
}

static void draw_viz(WINDOW* viz, State* s, int* visible, int cursor, int active)
{
    int rows, cols;
    getmaxyx(viz, rows, cols);
    werase(viz);

    draw_border(viz, "Visualizer", active ? COL_SELECT : COL_BORDER);

    int mid_row = rows / 2;
    int mid_col = cols / 2;

    AlgorithmStateBridge bridge = {0};
    telemetry_bridge_get(&bridge);

    if (!s->demo_ran)
    {
        /* idle state */
        wattron(viz, COLOR_PAIR(COL_VIZPANE) | A_BOLD);
        mvwprintw(viz, mid_row - 2, mid_col - 12, "  C DSA Interactive Suite  ");
        wattroff(viz, COLOR_PAIR(COL_VIZPANE) | A_BOLD);

        wattron(viz, COLOR_PAIR(COL_ITEM));
        mvwprintw(viz, mid_row, mid_col - 14, "Select an algorithm and press Enter");
        mvwprintw(viz, mid_row + 1, mid_col - 12, "Tab to switch panes");
        mvwprintw(viz, mid_row + 2, mid_col - 12, "<- -> or Space to expand/collapse");
        mvwprintw(viz, mid_row + 3, mid_col - 12, "q to quit");
        wattroff(viz, COLOR_PAIR(COL_ITEM));
    }
    else if (strlen(bridge.algorithm_name) > 0)
    {
        /* Live Side-by-Side Step Debugger and Memory Inspector Telemetry Display */
        wattron(viz, COLOR_PAIR(COL_VIZPANE) | A_BOLD);
        mvwprintw(viz, 2, 2, "Telemetry: %s (Step %d, Recurse Depth %d)", bridge.algorithm_name,
                  bridge.step_index, bridge.recursion_depth);
        wattroff(viz, COLOR_PAIR(COL_VIZPANE) | A_BOLD);

        /* Variables Panel (Left) */
        wattron(viz, COLOR_PAIR(COL_ITEM));
        mvwprintw(viz, 4, 2, "┌── Variables Inspector ───────────────────┐");
        for (int i = 0; i < MAX_TELEMETRY_VARIABLES; i++)
        {
            if (i < bridge.var_count)
            {
                mvwprintw(viz, 5 + i, 2, "│  %-12.12s : %-24.24s │", bridge.variables[i].name,
                          bridge.variables[i].value);
            }
            else
            {
                mvwprintw(viz, 5 + i, 2, "│  %-12s : %-24s │", "-", "-");
            }
        }
        mvwprintw(viz, 5 + MAX_TELEMETRY_VARIABLES, 2,
                  "└──────────────────────────────────────────┘");
        wattroff(viz, COLOR_PAIR(COL_ITEM));

        /* Memory Inspector Panel (Right) */
        if (cols > 75)
        {
            int start_col = cols - 44;
            wattron(viz, COLOR_PAIR(COL_ITEM));
            mvwprintw(viz, 4, start_col, "┌── Heap Memory Map ───────────────────────┐");
            for (int i = 0; i < MAX_TELEMETRY_ALLOCATIONS; i++)
            {
                if (i < bridge.alloc_count)
                {
                    int color = bridge.allocations[i].active ? COL_GREEN : COL_RED;
                    wattron(viz, COLOR_PAIR(color));
                    mvwprintw(viz, 5 + i, start_col + 3, "%s [%s] %zuB",
                              bridge.allocations[i].active ? "🟩" : "🟥",
                              bridge.allocations[i].label, bridge.allocations[i].size);
                    wattroff(viz, COLOR_PAIR(color));
                }
                else
                {
                    mvwprintw(viz, 5 + i, start_col + 3, "⬛ [Empty]");
                }
                /* Print padding for borders */
                mvwprintw(viz, 5 + i, start_col + 43, "│");
            }
            mvwprintw(viz, 5 + MAX_TELEMETRY_ALLOCATIONS, start_col,
                      "└──────────────────────────────────────────┘");
            wattroff(viz, COLOR_PAIR(COL_ITEM));
        }

        /* Status Bar (Bottom) */
        wattron(viz, COLOR_PAIR(COL_TITLE));
        mvwprintw(viz, rows - 4, 2, "Status: %s", bridge.status_message);
        wattroff(viz, COLOR_PAIR(COL_TITLE));
    }
    else
    {
        /* fallback show last ran info */
        wattron(viz, COLOR_PAIR(COL_VIZPANE) | A_BOLD);
        mvwprintw(viz, 2, 3, "Last run: %s", s->last_ran);
        wattroff(viz, COLOR_PAIR(COL_VIZPANE) | A_BOLD);

        wattron(viz, COLOR_PAIR(COL_ITEM));
        mvwprintw(viz, 4, 3, "Demo ran in full terminal mode.");
        mvwprintw(viz, 5, 3, "Press Enter again to re-run.");
        mvwprintw(viz, 7, 3, "No active telemetry data was captured.");
        wattroff(viz, COLOR_PAIR(COL_ITEM));
    }

    /* preview selected item name at bottom */
    int ei = visible[cursor];
    if (!ENTRIES[ei].is_folder && ENTRIES[ei].fn != NULL)
    {
        wattron(viz, COLOR_PAIR(COL_STATUS));
        mvwprintw(viz, rows - 2, 2, " Ready: %-30s ", ENTRIES[ei].name);
        wattroff(viz, COLOR_PAIR(COL_STATUS));
    }

    wrefresh(viz);

    (void)mid_col;
    (void)mid_row;
}

static void draw_status(WINDOW* status, ActivePane active, const State* s)
{
    int cols;
    getmaxyx(status, (int){0}, cols);
    werase(status);
    wattron(status, COLOR_PAIR(COL_STATUS));

    if (s && (s->searching || s->search_query[0] != '\0'))
    {
        mvwprintw(status, 0, 0, " Search: %s_ (Enter Run, ESC Clear)", s->search_query);
    }
    else if (active == PANE_NAV)
    {
        mvwprintw(status, 0, 0,
                  " Up/Down Nav  / Search  Enter Run  Space/<- -> Expand  Tab Switch pane  q Quit");
    }
    else
    {
        mvwprintw(status, 0, 0, " Tab Switch pane  q Quit");
    }

    /* pad to full width */
    int len = getcurx(status);
    for (int i = len; i < cols; i++)
        waddch(status, ' ');

    wattroff(status, COLOR_PAIR(COL_STATUS));
    wrefresh(status);

    (void)cols;
}

/* ── run a demo ─────────────────────────────────────────────────────────────── */
static void run_demo(demo_fn fn, const char* name, State* s)
{
    /* hand terminal back to normal mode */
    endwin();

    /* clear the screen and show a fresh header for this demo */
    display_header(name);
    fn();
    printf("\n\033[1;36m═══ End of %s ═══\033[0m\n", name);
    printf("\nExiting %s demo...", name);
    fflush(stdout);

    sleep_seconds(2);

    /* reclaim terminal */
    refresh();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);

    /* update state */
    strncpy(s->last_ran, name, sizeof(s->last_ran) - 1);
    s->last_ran[sizeof(s->last_ran) - 1] = '\0';
    s->demo_ran = 1;
}

/* ── main loop ──────────────────────────────────────────────────────────────── */
void tui_run(void)
{
    // setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    init_colors();

    int visible[256];
    int vis_count;

    State s = {.nav_cursor = 0, .active = PANE_NAV, .last_ran = {0}, .demo_ran = 0};

    int ch;

    while (1)
    {
        int rows, cols;
        getmaxyx(stdscr, rows, cols);

        /* layout: 1/3 nav | 2/3 viz | 1 row status */
        int nav_w = cols / 3;
        int viz_w = cols - nav_w;
        int content_h = rows - 1; /* leave 1 row for status bar */

        WINDOW* nav_win = newwin(content_h, nav_w, 0, 0);
        WINDOW* viz_win = newwin(content_h, viz_w, 0, nav_w);
        WINDOW* status_win = newwin(1, cols, rows - 1, 0);

        keypad(nav_win, TRUE);
        keypad(viz_win, TRUE);

        /* build visible list */
        vis_count = build_visible(visible, 256, s.search_query);

        /* clamp cursor */
        if (s.nav_cursor >= vis_count)
            s.nav_cursor = vis_count - 1;
        if (s.nav_cursor < 0)
            s.nav_cursor = 0;

        draw_nav(nav_win, visible, vis_count, s.nav_cursor, s.active == PANE_NAV);
        draw_viz(viz_win, &s, visible, s.nav_cursor, s.active == PANE_VIZ);
        draw_status(status_win, s.active, &s);

        /* input from active pane */
        WINDOW* active_win = (s.active == PANE_NAV) ? nav_win : viz_win;
        ch = wgetch(active_win);

        if (s.searching)
        {
            if (ch == 27 || ch == 3) /* ESC or Ctrl+C */
            {
                s.searching = 0;
                s.search_query[0] = '\0';
                s.nav_cursor = 0;
            }
            else if (ch == KEY_BACKSPACE || ch == 127 || ch == 8)
            {
                size_t qlen = strlen(s.search_query);
                if (qlen > 0)
                {
                    s.search_query[qlen - 1] = '\0';
                }
                if (s.search_query[0] == '\0')
                {
                    s.searching = 0;
                }
                s.nav_cursor = 0;
            }
            else if (ch == '\n' || ch == KEY_ENTER)
            {
                if (vis_count > 0 && s.nav_cursor >= 0 && s.nav_cursor < vis_count)
                {
                    int ei = visible[s.nav_cursor];
                    Entry* e = &ENTRIES[ei];
                    if (!e->is_folder && e->fn != NULL)
                    {
                        delwin(nav_win);
                        delwin(viz_win);
                        delwin(status_win);
                        run_demo(e->fn, e->name, &s);
                        continue;
                    }
                }
                s.searching = 0;
            }
            else if (ch >= 32 && ch <= 126)
            {
                size_t qlen = strlen(s.search_query);
                if (qlen < sizeof(s.search_query) - 1)
                {
                    s.search_query[qlen] = (char)ch;
                    s.search_query[qlen + 1] = '\0';
                }
                s.nav_cursor = 0;
            }
            delwin(nav_win);
            delwin(viz_win);
            delwin(status_win);
            continue;
        }

        switch (ch)
        {
            case KEY_RESIZE:
                clear();
                break;

            case '/':
            case 's':
            case 'S':
                if (s.active == PANE_NAV)
                {
                    s.searching = 1;
                    s.search_query[0] = '\0';
                    s.nav_cursor = 0;
                    break;
                }
                break;

            case 'q':
            case 'Q':
                delwin(nav_win);
                delwin(viz_win);
                delwin(status_win);
                endwin();
                return;

            case '\t':
                /* switch active pane */
                s.active = (s.active == PANE_NAV) ? PANE_VIZ : PANE_NAV;
                break;

            case KEY_UP:
            case 'k':
                if (s.active == PANE_NAV && s.nav_cursor > 0)
                    s.nav_cursor--;
                break;

            case KEY_DOWN:
            case 'j':
                if (s.active == PANE_NAV && s.nav_cursor < vis_count - 1)
                    s.nav_cursor++;
                break;

            case KEY_LEFT:
            case 'h':
            {
                /* collapse folder or jump to parent */
                if (vis_count > 0 && s.nav_cursor >= 0 && s.nav_cursor < vis_count)
                {
                    int ei = visible[s.nav_cursor];
                    if (ENTRIES[ei].is_folder && ENTRIES[ei].expanded)
                    {
                        ENTRIES[ei].expanded = 0;
                    }
                    else
                    {
                        /* jump to parent folder */
                        int parent = find_parent(ei);
                        if (parent >= 0)
                        {
                            /* find parent in visible list */
                            vis_count = build_visible(visible, 256, s.search_query);
                            for (int i = 0; i < vis_count; i++)
                            {
                                if (visible[i] == parent)
                                {
                                    s.nav_cursor = i;
                                    break;
                                }
                            }
                        }
                    }
                }
                break;
            }

            case KEY_RIGHT:
            case 'l':
            case ' ':
            {
                /* expand folder */
                if (vis_count > 0 && s.nav_cursor >= 0 && s.nav_cursor < vis_count)
                {
                    int ei = visible[s.nav_cursor];
                    if (ENTRIES[ei].is_folder)
                        ENTRIES[ei].expanded = !ENTRIES[ei].expanded;
                }
                break;
            }

            case '\n':
            case KEY_ENTER:
            {
                if (vis_count > 0 && s.nav_cursor >= 0 && s.nav_cursor < vis_count)
                {
                    int ei = visible[s.nav_cursor];
                    Entry* e = &ENTRIES[ei];

                    if (e->is_folder)
                    {
                        /* toggle expand */
                        e->expanded = !e->expanded;
                    }
                    else if (e->fn != NULL)
                    {
                        /* run demo */
                        delwin(nav_win);
                        delwin(viz_win);
                        delwin(status_win);
                        run_demo(e->fn, e->name, &s);
                        /* windows recreated next loop iteration */
                        continue;
                    }
                }
                break;
            }

            default:
                break;
        }

        delwin(nav_win);
        delwin(viz_win);
        delwin(status_win);
    }
}
#else
void tui_run(void)
{
    printf("\n\033[1;33m⚠️  Warning: NCURSES is missing or disabled.\033[0m\n");
    printf("\033[1;36m=== ANSI Fallback Console Dashboard ===\033[0m\n");

    int visible[256];
    int vis_count = build_visible(visible, 256, NULL);
    int demo_count = 0;
    int demo_mapping[256];

    for (int i = 0; i < vis_count; i++)
    {
        int idx = visible[i];
        if (ENTRIES[idx].is_folder)
        {
            printf("\n\033[1;34m[%s]\033[0m\n", ENTRIES[idx].name);
        }
        else if (ENTRIES[idx].fn != NULL)
        {
            demo_mapping[demo_count] = idx;
            printf("  %d. %s\n", ++demo_count, ENTRIES[idx].name);
        }
    }

    printf("\nSelect a demo to run (1-%d, or -1 to exit): ", demo_count);
    int choice;
    if (scanf("%d", &choice) == 1 && choice >= 1 && choice <= demo_count)
    {
        int target_idx = demo_mapping[choice - 1];
        printf("\n\033[1;32mRunning %s...\033[0m\n", ENTRIES[target_idx].name);
        ENTRIES[target_idx].fn();
    }
}
#endif
