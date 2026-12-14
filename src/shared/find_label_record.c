#include "compiler_abi.h"
#include "ir_actions.h"
#include "goto_labels.h"

int lib_strcmp(const char *left, const char *right);
size_t lib_strlen(const char *text);
char *lib_strcpy(char *destination, const char *source);

SdsGotoLabel *find_label_record(const char *name)
{
  for ( SdsGotoLabel *label = label_list; label; label = label->next )
  {
    if ( lib_strcmp(name, label->name) == 0 )
      return label;
  }

  SdsGotoLabel *label = allocate_label_record();
  label->next = label_list;
  label->state = SDS_GOTO_LABEL_UNRESOLVED;
  label->pending = 0;
  char *label_name = allocate_action_text((int)lib_strlen(name) + 1);
  label->name = label_name;
  lib_strcpy(label_name, name);
  label_list = label;
  return label;
}
