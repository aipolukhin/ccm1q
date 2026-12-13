/* Read a MORE directive. Negative counts set the new default
 * page length. A zero continue count uses the existing default. */
#include "compiler_abi.h"
extern FILE pager_stdin;
extern FILE pager_stdout;
extern int lib_fileno(FILE *);
extern int lib_isatty(int);
extern void push_console_input_state(char, int);
extern void pop_console_input_state(void);
extern int flush_stderr(void);
extern int flush_stdout(void);
extern int write_pager_string(const char *);
extern int write_pager_byte(int);
extern int read_console_command_key(void);
extern int lib_atoi(const char *);
extern const char pager_prompt[];
extern const char pager_clear_prompt[];
extern const char pager_help[];
int prompt_for_page(int *lines);

int prompt_for_page(int *lines)
{
    if (!lib_isatty(lib_fileno(&pager_stdin)) || !lib_isatty(lib_fileno(&pager_stdout))) {
        *lines = 0;
        return 1;
    }

    push_console_input_state(0, 1);
    flush_stderr();
    int keep_paging = 1;
    int count;
    for (;;) {
        write_pager_string(pager_prompt);
        flush_stdout();
        char digits[8];
        unsigned int used = 0;
        int key;
        while ((key = read_console_command_key()) >= '0' && key <= '9') {
            if (used < 5)
                digits[used++] = (char)key;
        }
        write_pager_string(pager_clear_prompt);
        flush_stdout();
        digits[used] = '\0';
        count = lib_atoi(digits);
        if (key == -1 || key == 'q' || key == 'Q' || key == 'x') {
            count = key == 'x';
            keep_paging = 0;
            break;
        }
        if (key == '\r' || key == '\n') {
            count = count ? -count : 1;
            break;
        }
        if (key == ' ')
            break;
        if (key == '?')
            write_pager_string(pager_help);
        else
            write_pager_byte('\a');
    }
    *lines = count;
    pop_console_input_state();
    return keep_paging;
}
