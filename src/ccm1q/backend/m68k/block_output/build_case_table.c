#include "compiler_abi.h"
extern const void **__cdecl copy_block_list(unsigned int *, int, int);
extern int *__cdecl allocate_block128(int *);
extern int poll_break();
extern int poll_break_counter;
extern void __cdecl lib_qsort(void *Base, size_t NumOfElements, size_t SizeOfElements, _CoreCrtNonSecureSearchSortCompareFunction CompareFunction);
extern int __cdecl compare_case_values(unsigned int *, unsigned int *);
extern int __cdecl vfree(char *, unsigned int);
extern void *ccm1q_ref_block_part_pool;
int __cdecl build_case_table(int switch_record, int case_set);

int __cdecl build_case_table(int switch_record, int case_set)
{
  int width;
  unsigned int *output_block;
  unsigned int work_list[10];
  unsigned int *output_current;
  int width_mask;
  unsigned int least;
  unsigned int work_block;
  unsigned int *chosen;
  int signed_value;
  unsigned int *case_view;
  unsigned int sign_bit;
  unsigned int *block;
  unsigned int *trimmed;

  copy_block_list(work_list, case_set, 0);
  case_view = (unsigned int *)case_set;
  work_list[2] = *(unsigned int *)(case_set + 16);
  work_list[3] = *(unsigned int *)(case_set + 12);
  work_list[5] = *(unsigned int *)(case_set + 28);
  work_list[6] = *(unsigned int *)(case_set + 24);
  work_list[4] = 0;
  work_list[7] = 0;
  work_list[8] = 0;
  width = *(char *)(case_set + 87);
  if ( width == 8 )
  {
    width_mask = 255;
    sign_bit = 128;
  }
  else if ( width == 16 )
  {
    width_mask = 0xFFFF;
    sign_bit = 0x8000;
  }
  else
  {
    width_mask = -1;
    sign_bit = 0x80000000;
  }
  ccm_copy_bytes_forward((void *)(case_set + 44), work_list, 0x28u);
  allocate_block128((int *)&work_block);
  copy_block_list(work_list, case_set, 1);
  for ( block = (unsigned int *)work_list[0]; block; block = (unsigned int *)*block )
  {
    if ( (unsigned int)++poll_break_counter >= 0xA )
      poll_break();
    trimmed = block;
    lib_qsort(block + 2, block[1], 8u, (_CoreCrtNonSecureSearchSortCompareFunction)compare_case_values);
  }
  output_current = *(unsigned int **)(case_set + 44);
  chosen = (unsigned int *)work_list[0];
  while ( chosen )
  {
    chosen = 0;
    least = *(unsigned int *)(case_set + 16);
    for ( block = (unsigned int *)work_list[0]; block; block = (unsigned int *)*block )
    {
      for ( trimmed = block; trimmed[1] && trimmed[2 * trimmed[1] + 1] == *(unsigned int *)(switch_record + 40); --trimmed[1] )
        ;
      if ( trimmed[1] && trimmed[2 * trimmed[1]] <= least )
      {
        least = trimmed[2 * trimmed[1]];
        chosen = block;
      }
    }
    if ( chosen )
    {
      if ( output_current[1] == 15 )
      {
        output_current = (unsigned int *)*output_current;
        output_current[1] = 0;
      }
      output_block = output_current;
      trimmed = chosen;
      output_current[2 * output_current[1] + 3] = chosen[2 * chosen[1] + 1];
      output_block[2 * output_block[1]++ + 2] = least;
      --trimmed[1];
      case_view = (unsigned int *)case_set;
      ++*(unsigned int *)(case_set + 60);
      if ( case_view[13] > least )
        case_view[13] = least;
      if ( case_view[14] < least )
        case_view[14] = least;
      signed_value = least & width_mask;
      if ( (sign_bit & least & width_mask) != 0 )
        signed_value |= ~width_mask;
      if ( (signed int)case_view[16] > (signed int)signed_value )
        case_view[16] = signed_value;
      if ( (signed int)case_view[17] < (signed int)signed_value )
        case_view[17] = signed_value;
      case_view[18] |= least;
      case_view[19] |= least - case_view[13];
    }
  }
  if ( output_current )
    *output_current = 0;
  return vfree((char *)ccm1q_ref_block_part_pool, work_block);
}
