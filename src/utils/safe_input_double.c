#include "help.h"
#include "safe_input.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int safe_input_double(double* input, const char* prompt, double min_val, double max_val)
{
    if (getenv("DSA_TEST_MODE") != NULL)
    {
        return 0;
    }

    int c;
    char buffer[INPUT_BUFFER_SIZE];

    while (1)
    {
        if (prompt)
        {
            printf("%s", prompt);
            fflush(stdout);
        }

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            if (feof(stdin))
            {
                clearerr(stdin);
            }
            printf("input ended unexpectedly\n");
            return INPUT_EXIT_SIGNAL;
        }

        if (strchr(buffer, '\n') == NULL)
        {
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }

        trim_newline(buffer);

        if (strcmp(buffer, "help") == 0)
        {
            launch_help_page();
            continue;
        }

        double value;
        char extra_char;

        if (sscanf(buffer, "%lf %c", &value, &extra_char) == 1 && isfinite(value))
        {
            // Successfully parsed a finite number
        }
        else
        {
            if (strcmp(buffer, "-1") == 0)
            {
                return INPUT_EXIT_SIGNAL;
            }
            printf("Invalid input. Only enter numerical values.\n");
            printf("press 'ENTER' to try again :- ");
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            continue;
        }

        if (value == -1.0)
        {
            return INPUT_EXIT_SIGNAL;
        }

        if (value < min_val || value > max_val)
        {
            printf("only enter values between %g and %g.\n", min_val, max_val);
            printf("press 'ENTER' to try again :- ");
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            continue;
        }

        *input = value;
        return 1;
    }
}
