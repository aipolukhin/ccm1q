#include "compiler_abi.h"
extern unsigned int tail_match_group(unsigned int);
extern unsigned int *allocate_tail_match(unsigned int *);
extern unsigned int insert_tail_match(int, void *);
int record_tail_match(unsigned int *extent)
{
  int group;
  void *match;

  group = tail_match_group(extent[5]);
  allocate_tail_match(&match);
  ccm_copy_bytes_forward(match, extent, 0x20u);
  return insert_tail_match(group, match);
}
