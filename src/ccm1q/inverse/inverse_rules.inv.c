/* The rules' switches shared by the inverses (a negative control for each rule, the gate stage `negative`).

   A rule of an inverse is guarded by inv_rules_off("<id>"): with the environment's INV_RULE_OFF naming the id (a
   comma-separated list) the rule does not apply, so its live test (tools/gate/negative_rules.txt) must fail; unset (the
   decompiler, every gate stage but `negative`) it always applies. */
#include "ccm1q_raw.h"
#include "inverse.h"
char *getenv(const char *name);

/* 1 when INV_RULE_OFF names the rule id (a whole item of its comma-separated list), else 0.  The environment read once.
   O(1) without the list (the decompiler's runs), else O(the list's length) */
int inv_rules_off(const char *id)
{
  static const char *list;
  static int read;
  const char *at;
  int n;
  if ( !read )
    list = getenv("INV_RULE_OFF"), read = 1;
  if ( !list )
    return 0;
  for ( n = (int)strlen(id), at = list; at && (at = strstr(at, id)); at += n )
    if ( (at == list || at[-1] == ',') && (at[n] == 0 || at[n] == ',') )
      return 1;
  return 0;
}
