/* Expand %s for the pager. After the first substitution the
 * second string remains the replacement for every subsequent %s. */
#include "compiler_abi.h"
extern int write_pager_string(const char *);
extern int write_pager_byte(int);
int write_pager_format(const char *format, const char *first, const char *following);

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
