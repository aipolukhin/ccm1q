/* Inverse of emit_branch (0041fdbc), from its code: condition 12 prints nothing; the others
   print "\tB" (conditions below 13) or "\tFB", the condition's name (branch_always_name
   "RA" for 11, else branch_condition_names, 23 names), a tab and put_label_line of the
   label.  So the prefix chooses the range, the name the condition in it (lfind over the
   names), the rest the label (inv_put_label_line); the characters read, or -1.  0
   characters stand for condition 12 (any label). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *branch_condition_names_inverse[23] __asm__("PTR_DAT_004abfe0");
extern char branch_always_name_inverse[] __asm__("DAT_004a46bc");
extern char fp_branch_prefix_inverse[] __asm__("DAT_004a46c0");
extern char branch_prefix_inverse[] __asm__("DAT_004a46c4");
void *lfind(const void *key, const void *base, unsigned int *n, unsigned int size, int (*compare)(const void *, const void *));

static unsigned int name_length;
static int compare_name(const void *key, const void *entry)
{
  const char *name = *(char *const *)entry;
  return strlen(name) != name_length || strncmp((const char *)key, name, name_length);
}

int inv_emit_branch(const char *text, int *condition, char *label)
{
  static char *names[23];
  const char *prefix;
  char **found;
  unsigned int first, count;
  int at, n;
  if ( !strncmp(text, fp_branch_prefix_inverse, strlen(fp_branch_prefix_inverse)) )
    prefix = fp_branch_prefix_inverse, first = 13, count = 10;
  else if ( !strncmp(text, branch_prefix_inverse, strlen(branch_prefix_inverse)) )
    prefix = branch_prefix_inverse, first = 0, count = 12;
  else
    return *condition = 12, 0;
  memcpy(names, branch_condition_names_inverse, sizeof(names));
  names[11] = branch_always_name_inverse;
  at = (int)strlen(prefix);
  name_length = strcspn(text + at, "\t");
  if ( text[at + (int)name_length] != '\t' || !(found = lfind(text + at, names + first, &count, sizeof(char *), compare_name)) )
    return -1;
  *condition = (int)(found - names);
  at += (int)name_length + 1;
  if ( (n = inv_put_label_line(text + at, label)) < 0 )
    return -1;
  return at + n + 2;   /* (the '_', the name, the newline) */
}
