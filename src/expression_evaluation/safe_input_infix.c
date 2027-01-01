#include "help.h"
#include "safe_input.h"
#include "string.h"
#include <ctype.h>
#include <stdio.h>

// this function returns 1 on valid infix expression and 0 on EOF/failure, -111 on exit signal ie
// 'X' input can not contain whitespaces

int validate_infix_expr(char* buff, size_t size, const char* prompt)
{
    while (1)
    {
        if (prompt)
        {
            printf("%s", prompt);
            fflush(stdout);
        }
        if (!fgets(buff, size, stdin))
        { // return code 0 represents EOF
            clearerr(stdin);
            printf("\ninput ended unexpectedly\n");
            return 0;
        }
        trim_newline(buff);

        // Intercept help command
        if (strcmp(buff, "help") == 0)
        {
            launch_help_page();
            continue;
        }

        if (buff[0] == 'X' && buff[1] == '\0')
        { // when user enters 'X'
            return INPUT_EXIT_SIGNAL;
        }
        size_t i = 0;
        int balance = 0;
        int expect_operand = 1; // 1 = need an operand or '(', 0 = need an operator or ')'

        while (buff[i] != '\0')
        { // main while loop which does the infix expression validation
            char c = buff[i];
            int is_operand = isalnum((unsigned char)c) != 0;
            int is_operator = c == '+' || c == '-' || c == '*' || c == '/';

            if (!is_operand && !is_operator && c != '(' && c != ')')
            {
                printf("\ninvalid character: %c\n", c);
                printf(
                    "\nonly alphanumeric character, parantheses, +,-,*,/ operators are "
                    "supported.\neg - A+B-C*D/E+(F-G) is a valid"
                    " infix expression where alphabets can be any alphanumeric character - A,b,1,2 "
                    "etc");

                return 0;
            }

            // operands and '(' start a term, operators and ')' must follow one
            int starts_term = is_operand || c == '(';
            if (starts_term != expect_operand)
            {
                printf("\ninvalid: unexpected '%c' at position %zu\n", c, i + 1);
                return 0;
            }

            if (c == '(')
            {
                balance++;
            }
            else if (c == ')')
            {
                balance--;
                if (balance < 0)
                {
                    printf("\ninvalid: ')' before '('\n");
                    return 0;
                }
            }
            else
            {
                expect_operand = is_operator;
            }
            i++;
        } // end of main while loop which performs validation
        if (expect_operand)
        {
            printf("\ninvalid: expression is empty or incomplete\n");
            return 0;
        }
        if (balance != 0)
        {
            printf("\ninvalid: '(' without ')'\n");
            return 0;
        }
        return 1; // return code 1 represents valid string input
    }
}