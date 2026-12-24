#define _POSIX_C_SOURCE 200809L

#include "help.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct
{
    FILE* input;
    FILE* output;
    int saved_stdin;
    int saved_stdout;
} StdioCapture;

static void capture_begin(StdioCapture* capture, const char* input)
{
    fflush(stdout);

    capture->input = tmpfile();
    assert(capture->input != NULL);
    fputs(input, capture->input);
    rewind(capture->input);

    capture->output = tmpfile();
    assert(capture->output != NULL);

    capture->saved_stdin = dup(STDIN_FILENO);
    capture->saved_stdout = dup(STDOUT_FILENO);
    assert(capture->saved_stdin >= 0);
    assert(capture->saved_stdout >= 0);

    assert(dup2(fileno(capture->input), STDIN_FILENO) >= 0);
    assert(dup2(fileno(capture->output), STDOUT_FILENO) >= 0);
    clearerr(stdin);
}

static char* capture_end(StdioCapture* capture)
{
    fflush(stdout);

    assert(dup2(capture->saved_stdin, STDIN_FILENO) >= 0);
    assert(dup2(capture->saved_stdout, STDOUT_FILENO) >= 0);
    close(capture->saved_stdin);
    close(capture->saved_stdout);

    long output_length = ftell(capture->output);
    assert(output_length >= 0);
    rewind(capture->output);

    char* output = malloc((size_t)output_length + 1);
    assert(output != NULL);
    size_t bytes_read = fread(output, 1, (size_t)output_length, capture->output);
    assert(bytes_read == (size_t)output_length);
    output[output_length] = '\0';

    fclose(capture->input);
    fclose(capture->output);
    return output;
}

static char* render_help_page(const char* input)
{
    StdioCapture capture;
    capture_begin(&capture, input);
    launch_help_page();
    return capture_end(&capture);
}

static void test_system_utilities_help_has_no_serialization(void)
{
    char* output = render_help_page("20\n\n-1\n");

    assert(strstr(output, "System Utilities & Telemetry Help") != NULL);
    assert(strstr(output, "Help: System Utilities & Telemetry") != NULL);
    assert(strstr(output, "Serialization") == NULL);
    assert(strstr(output, "SERIALIZATION") == NULL);
    assert(strstr(output, "serialized") == NULL);

    free(output);
    printf("test_system_utilities_help_has_no_serialization passed!\n");
}

static void test_general_help_has_no_removed_serialization_flags(void)
{
    char* output = render_help_page("22\n\n-1\n");

    assert(strstr(output, "--load-graph") != NULL);
    assert(strstr(output, "--load-wgraph") != NULL);
    assert(strstr(output, "--load-bst") == NULL);
    assert(strstr(output, "--load-avl") == NULL);

    free(output);
    printf("test_general_help_has_no_removed_serialization_flags passed!\n");
}

int main(void)
{
    unsetenv("DSA_TEST_MODE");
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    test_system_utilities_help_has_no_serialization();
    test_general_help_has_no_removed_serialization_flags();

    printf("All Help Tests Passed!\n");
    return 0;
}
