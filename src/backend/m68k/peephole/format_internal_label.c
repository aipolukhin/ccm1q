#include "label_text.h"

int ccm_template_error(char *message);
extern char zero_generated_label_error[];
extern char generated_label_text_buffer[16];

char *format_internal_label(unsigned int number)
{
  /* The buffer reserves its last byte after the string terminator. */
  char *digit = generated_label_text_buffer + sizeof(generated_label_text_buffer) - 2;

  if (!number)
    ccm_template_error(zero_generated_label_error);
  *digit = '\0';
  do {
    *--digit = '0' + (number & 7u);
    number >>= 3;
  } while (number);
  return digit;
}
