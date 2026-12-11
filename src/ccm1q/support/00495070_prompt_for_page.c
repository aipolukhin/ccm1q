/* 00495070. Read a MORE directive. Negative counts set the new default
 * page length. A zero continue count uses the existing default. */
#include "ccm1q_raw.h"
extern FILE pager_stdin __asm__("PTR_DAT_004b6080");
extern FILE pager_stdout __asm__("DAT_004b60a0");
extern int lib_fileno(FILE *) __asm__("FUN_0049ecc0");
extern int lib_isatty(int) __asm__("FUN_0049af90");
extern void push_console_input_state(char, int) __asm__("FUN_00496813");
extern void pop_console_input_state(void) __asm__("FUN_00496770");
extern int flush_stderr(void) __asm__("FUN_00495778");
extern int flush_stdout(void) __asm__("FUN_004952c8");
extern int write_pager_string(const char *) __asm__("FUN_0049528f");
extern int write_pager_byte(int) __asm__("FUN_00495250");
extern int read_console_command_key(void) __asm__("FUN_00496925");
extern int lib_atoi(const char *) __asm__("FUN_004990a0");
extern const char pager_prompt[] __asm__("s_..._M_O_R_E_..._004b5ddc");
extern const char pager_clear_prompt[] __asm__("s__004b5dec");
extern const char pager_help[] __asm__("s_<return>_1_line_<space>_1_page_5_004b5e00");
int prompt_for_page(int *lines) __asm__("FUN_00495070");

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
