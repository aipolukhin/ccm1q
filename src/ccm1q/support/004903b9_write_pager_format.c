/* 004903b9. Expand %s for the pager. After the first substitution the
 * second string remains the replacement for every subsequent %s. */
#include "ccm1q_raw.h"
extern int write_pager_string(const char *) __asm__("FUN_0049528f");
extern int write_pager_byte(int) __asm__("FUN_00495250");
int write_pager_format(const char *format, const char *first, const char *following) __asm__("FUN_004903b9");

int write_pager_format(const char *format, const char *first, const char *following)
{
    while (*format) {
        if (format[0] == '%' && format[1] == 's') {
            write_pager_string(first);
            first = following;
            format += 2;
        } else {
            write_pager_byte(*format++);
        }
    }
    return 0;
}
