/* Write message text through the diagnostic pager. */
#include "compiler_abi.h"

extern FILE debug_output_file;
extern int (*pager_byte_sink)(int);
int lib_fputc(int, FILE *);
int write_pager_byte(int);
int write_pager_string(const char *);
int write_pager_format(const char *, const char *, const char *);
int account_stdout_page(const char *, int);
const char *write_paged_message_list(const char *const *messages, const char *first,
                                    const char *following);

/* Dispatch a pager character to the alternate sink or stdout. */
int write_pager_byte(int character)
{
  return pager_byte_sink ? pager_byte_sink(character) : lib_fputc(character, &debug_output_file);
}

/* Send each byte of a pager string to the current sink. */
int write_pager_string(const char *text)
{
  while (*text)
    write_pager_byte(*text++);
  return 0;
}

/* Expand %s for the pager. After the first substitution the
 * second string remains the replacement for every subsequent %s. */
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

/* Pager format entry for a string with one substitution. */
int write_single_pager_format(const char *format, const char *value)
{
  return write_pager_format(format, value, 0);
}

/* Account for each message's format before printing it. Both
 * substitution arguments start over at the next array element. */
const char *write_paged_message_list(const char *const *messages, const char *first, const char *following)
{
  for (; *messages; ++messages) {
    account_stdout_page(*messages, 0);
    write_pager_format(*messages, first, following);
  }
  return *messages;
}
