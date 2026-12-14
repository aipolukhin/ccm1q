#include "compiler_abi.h"
#include "../crt_wildcard.h"

void *lib_malloc(size_t size);
extern CrtWildcardArgument *crt_wildcard_head;
extern CrtWildcardArgument *crt_wildcard_tail;

int crt_append_wildcard_cell(unsigned char *text)
{
  CrtWildcardArgument *argument = lib_malloc(sizeof(*argument));
  if (!argument)
    return -1;

  argument->text = text;
  argument->next = 0;
  if (crt_wildcard_head)
    crt_wildcard_tail->next = argument;
  else
    crt_wildcard_head = argument;
  crt_wildcard_tail = argument;
  return 0;
}
