/* 004900dd. Poll for interruption and account for diagnostic lines.
 * A null text resets the page length. Output is written by the caller. */
#include "ccm1q_raw.h"
extern int poll_break(void) __asm__("FUN_0048e538");
extern char *lib_strchr(const char *, int) __asm__("_strchr");
extern int lib_fileno(FILE *) __asm__("FUN_0049ecc0");
extern int lib_isatty(int) __asm__("FUN_0049af90");
extern int prompt_for_page(int *) __asm__("FUN_00495070");
extern FILE pager_stdin __asm__("PTR_DAT_004b6080");
extern FILE pager_stdout __asm__("DAT_004b60a0");
extern FILE pager_stderr __asm__("DAT_004b60c0");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int page_length __asm__("DAT_004bb928");
extern int page_lines_remaining __asm__("DAT_004bb92c");
extern int reset_page_length __asm__("DAT_004b5654");
extern void (*pager_quit_callback)(void) __asm__("PTR_FUN_004b5dd4");

int account_pager_output(const char *text, int extra_lines, int require_stderr_terminal) __asm__("FUN_004900dd");

int account_pager_output(const char *text, int extra_lines, int require_stderr_terminal)
{
    ++poll_break_counter;
    int result = poll_break();
    if (reset_page_length || !text) {
        page_length = text || !extra_lines ? 20 : extra_lines;
        reset_page_length = 0;
        result = page_lines_remaining = page_length;
    }
    if (!text || page_lines_remaining < 0)
        return result;

    int line_count = 0;
    const char *remainder = text;
    const char *newline;
    while ((newline = lib_strchr(remainder, '\n'))) {
        ++line_count;
        remainder = newline + 1;
    }
    int first_pending_byte = *remainder;
    if (extra_lines) {
        line_count += extra_lines;
        first_pending_byte = 0;
    }

    if (line_count <= page_lines_remaining) {
        result = page_lines_remaining;
        if (line_count) {
            if (!lib_isatty(lib_fileno(&pager_stdout)) ||
                !lib_isatty(lib_fileno(&pager_stdin)) ||
                (require_stderr_terminal && !lib_isatty(lib_fileno(&pager_stderr))))
                return 0;
            page_lines_remaining -= line_count;
            result = line_count;
        }
        if (page_lines_remaining)
            return result;
        if (!first_pending_byte)
            return 0;
    }

    if (!lib_isatty(lib_fileno(&pager_stdout)) || !lib_isatty(lib_fileno(&pager_stdin)))
        return 0;
    int requested_lines;
    if (!prompt_for_page(&requested_lines)) {
        if (!requested_lines) {
            page_lines_remaining = page_length;
            pager_quit_callback();
        }
        page_lines_remaining = -1;
        return 0;
    }

    if (requested_lines < 0) {
        page_length = -requested_lines;
        page_lines_remaining = page_length;
    } else {
        page_lines_remaining = requested_lines ? requested_lines : page_length;
    }
    page_lines_remaining -= line_count;
    if (page_lines_remaining < 0)
        page_lines_remaining = 0;
    return line_count;
}
