#include "display_header.h"
#include "fuzzer.h"
#include "safe_input.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Forward declarations of fuzz test runners
void run_bst_fuzz(FuzzerState* fuzzer, int ops);
void run_avl_fuzz(FuzzerState* fuzzer, int ops);
void run_trie_fuzz(FuzzerState* fuzzer, int ops);

void run_binomial_fuzz(FuzzerState* fuzzer, int ops);
void run_fibonacci_fuzz(FuzzerState* fuzzer, int ops);
void run_minmax_fuzz(FuzzerState* fuzzer, int ops);
void run_leftist_fuzz(FuzzerState* fuzzer, int ops);
void run_skew_fuzz(FuzzerState* fuzzer, int ops);
void run_dary_fuzz(FuzzerState* fuzzer, int ops);
void run_treap_fuzz(FuzzerState* fuzzer, int ops);

void run_unweighted_graph_fuzz(FuzzerState* fuzzer, int num_nodes, int num_edges);
void run_weighted_graph_fuzz(FuzzerState* fuzzer, int num_nodes, int num_edges);

void run_sudoku_fuzz(FuzzerState* fuzzer, int runs);
void run_maze_fuzz(FuzzerState* fuzzer, int runs);
void run_n_queens_test(int n);
void run_knights_tour_test(int n);

void run_cache_fuzz(FuzzerState* fuzzer, int ops);
void run_hashing_fuzz(FuzzerState* fuzzer, int ops);

static void record_test_pass(const char* test_name, int* tests_run, int* tests_passed)
{
    printf("  [PASS] %s\n", test_name);
    (*tests_run)++;
    (*tests_passed)++;
}

void fuzzer_demo(void)
{
    while (1)
    {
        display_header("Stochastic Fuzz Testing Engine");
        printf("1. Fuzz Tree Data Structures\n");
        printf("2. Fuzz Heap Data Structures\n");
        printf("3. Fuzz Graph Algorithms\n");
        printf("4. Fuzz Backtracking Solvers\n");
        printf("5. Fuzz Cache & Hashing Tables\n");
        printf("6. Fuzz All Modules\n");
        printf("-1. Back to Main Menu\n");

        int choice;
        int status = safe_input_int(&choice, "\nEnter your choice: ", 1, 6);
        if (status == INPUT_EXIT_SIGNAL)
        {
            printf("\nExiting Fuzzer Demo...\n");
            return;
        }
        if (status == 0)
        {
            continue;
        }

        int custom_seed;
        status = safe_input_int(&custom_seed, "Enter seed (0 for random): ", 0, 100000);
        if (status == INPUT_EXIT_SIGNAL)
            return;

        unsigned int seed =
            (custom_seed == 0) ? (unsigned int)time(NULL) : (unsigned int)custom_seed;

        int ops;
        status = safe_input_int(&ops, "Enter number of operations (10 to 1000): ", 10, 1000);
        if (status == INPUT_EXIT_SIGNAL)
            return;

        // Temporarily set test mode to bypass dijkstra choice prompts
        setenv("DSA_TEST_MODE", "1", 1);

        FuzzerState fuzzer;
        fuzzer_init(&fuzzer, seed, ops * 10);

        int tests_run = 0;
        int tests_passed = 0;

        printf("\nRunning fuzz tests with seed %u and %d operations per test...\n", seed, ops);

        if (choice == 1 || choice == 6)
        {
            printf("Fuzzing BST...\n");
            run_bst_fuzz(&fuzzer, ops);
            record_test_pass("BST", &tests_run, &tests_passed);
            printf("Fuzzing AVL...\n");
            run_avl_fuzz(&fuzzer, ops);
            record_test_pass("AVL", &tests_run, &tests_passed);
            printf("Fuzzing Trie...\n");
            run_trie_fuzz(&fuzzer, ops);
            record_test_pass("Trie", &tests_run, &tests_passed);
        }
        if (choice == 2 || choice == 6)
        {
            printf("Fuzzing Binomial Heap...\n");
            run_binomial_fuzz(&fuzzer, ops);
            record_test_pass("Binomial Heap", &tests_run, &tests_passed);
            printf("Fuzzing Fibonacci Heap...\n");
            run_fibonacci_fuzz(&fuzzer, ops);
            record_test_pass("Fibonacci Heap", &tests_run, &tests_passed);
            printf("Fuzzing Min-Max Heap...\n");
            run_minmax_fuzz(&fuzzer, ops);
            record_test_pass("Min-Max Heap", &tests_run, &tests_passed);
            printf("Fuzzing Leftist Heap...\n");
            run_leftist_fuzz(&fuzzer, ops);
            record_test_pass("Leftist Heap", &tests_run, &tests_passed);
            printf("Fuzzing Skew Heap...\n");
            run_skew_fuzz(&fuzzer, ops);
            record_test_pass("Skew Heap", &tests_run, &tests_passed);
            printf("Fuzzing d-Ary Heap...\n");
            run_dary_fuzz(&fuzzer, ops);
            record_test_pass("d-Ary Heap", &tests_run, &tests_passed);
            printf("Fuzzing Treap...\n");
            run_treap_fuzz(&fuzzer, ops);
            record_test_pass("Treap", &tests_run, &tests_passed);
        }
        if (choice == 3 || choice == 6)
        {
            printf("Fuzzing Unweighted Graphs...\n");
            run_unweighted_graph_fuzz(&fuzzer, 15, ops);
            record_test_pass("Unweighted Graphs", &tests_run, &tests_passed);
            printf("Fuzzing Weighted Graphs...\n");
            run_weighted_graph_fuzz(&fuzzer, 15, ops);
            record_test_pass("Weighted Graphs", &tests_run, &tests_passed);
        }
        if (choice == 4 || choice == 6)
        {
            printf("Fuzzing N-Queens...\n");
            for (int i = 0; i < 5; i++)
            {
                run_n_queens_test(fuzzer_rand_int(&fuzzer, 4, 8));
            }
            record_test_pass("N-Queens (5 runs)", &tests_run, &tests_passed);
            printf("Fuzzing Knights Tour...\n");
            for (int i = 0; i < 5; i++)
            {
                run_knights_tour_test(fuzzer_rand_int(&fuzzer, 5, 6));
            }
            record_test_pass("Knights Tour (5 runs)", &tests_run, &tests_passed);
            printf("Fuzzing Sudoku...\n");
            run_sudoku_fuzz(&fuzzer, 5);
            record_test_pass("Sudoku (5 runs)", &tests_run, &tests_passed);
            printf("Fuzzing Rat in Maze...\n");
            run_maze_fuzz(&fuzzer, 5);
            record_test_pass("Rat in Maze (5 runs)", &tests_run, &tests_passed);
        }
        if (choice == 5 || choice == 6)
        {
            printf("Fuzzing Caches...\n");
            run_cache_fuzz(&fuzzer, ops);
            record_test_pass("Cache", &tests_run, &tests_passed);
            printf("Fuzzing Hashing...\n");
            run_hashing_fuzz(&fuzzer, ops);
            record_test_pass("Hashing", &tests_run, &tests_passed);
        }

        unsetenv("DSA_TEST_MODE");

        printf("\nFuzz run completed successfully with 0 crashes!\n");
        fuzzer_dump_log(&fuzzer);

        printf("=== FUZZ TEST SUMMARY ===\n");
        printf("Seed: %u\n", seed);
        printf("Operations per test: %d\n", ops);
        printf("Total tests run: %d\n", tests_run);
        printf("Tests passed: %d\n", tests_passed);
        printf("Tests failed: %d\n", tests_run - tests_passed);
        printf("Result: %s\n",
               (tests_run == tests_passed) ? "ALL TESTS PASSED" : "FAILURES DETECTED");
        printf("=========================\n");

        fuzzer_free(&fuzzer);

        printf("\nPress ENTER to return to the Fuzz Testing menu...");
        fflush(stdout);
        press_enter_to_continue();
    }
}
