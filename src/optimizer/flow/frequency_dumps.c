/* Print operand use and definition frequencies. */
#include "compiler_abi.h"
#include "flow_lists.h"

int lib_fprintf(FILE *, const char *, ...);
int lib_fflush(FILE *);
SdsEventHandleRecord *get_act_handle(unsigned int);
const char *format_source_object_name(const SdsSourceScopeOwner *, char *);
extern FILE debug_output_file;
extern unsigned int statement_count;
extern SdsSourceScopeOwner *scope_owner_list;
char *format_frequency_count(unsigned char, char *);
unsigned char count_variant_definitions(const SdsEventHandleRecord *, const SdsSourceScopeOwner *);
unsigned char count_variant_uses(const SdsEventHandleRecord *, const SdsSourceScopeOwner *);
unsigned char count_invariant_uses(const SdsEventHandleRecord *, const SdsSourceScopeOwner *);

/* Print variant frequencies in ten-event groups. */
void dump_variant_frequencies(const SdsSourceFlowBlock *first_block)
{
  FILE *stream = &debug_output_file;
  lib_fprintf(stream, "\n*******************\nVariant Frequencies\n*******************\n");
  for (unsigned int first = first_block->first_statement->statement_index;
    first < statement_count; first += 10) {
    const unsigned int end = statement_count - first < 10 ? statement_count : first + 10;
    lib_fprintf(stream, "\n");
    for (unsigned int i = first; i < end; ++i)
      lib_fprintf(stream, "%8ld", (long)i);
    lib_fprintf(stream, "\n");
    for (unsigned int i = first; i < end; ++i)
      lib_fprintf(stream, "    ====");
    lib_fprintf(stream, "\n");

    for (SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
      if (owner->membership_index == (unsigned int)-1)
        continue;
      char buffer[256];
      for (unsigned int i = first; i < end; ++i) {
        const SdsEventHandleRecord *event = get_act_handle(i);
        lib_fprintf(stream, "%s,", format_frequency_count(count_variant_definitions(event, owner), buffer));
      }
      lib_fprintf(stream, "   = variant_defs[ %s ]\n", format_source_object_name(owner, buffer));
      for (unsigned int i = first; i < end; ++i) {
        const SdsEventHandleRecord *event = get_act_handle(i);
        lib_fprintf(stream, "%s,", format_frequency_count(count_variant_uses(event, owner), buffer));
      }
      lib_fprintf(stream, "   = variant_uses[ %s ]\n", format_source_object_name(owner, buffer));
      lib_fprintf(stream, "\n");
    }
  }
  lib_fflush(stream);
}

/* Print invariant frequencies in ten-event groups. */
void dump_invariant_frequencies(const SdsSourceFlowBlock *first_block)
{
  FILE *stream = &debug_output_file;
  lib_fprintf(stream, "\n*********************\nInvariant Frequencies\n*********************\n");
  for (unsigned int first = first_block->first_statement->statement_index;
    first < statement_count; first += 10) {
    const unsigned int end = statement_count - first < 10 ? statement_count : first + 10;
    lib_fprintf(stream, "\n");
    for (unsigned int i = first; i < end; ++i)
      lib_fprintf(stream, "%8ld", (long)i);
    lib_fprintf(stream, "\n");
    for (unsigned int i = first; i < end; ++i)
      lib_fprintf(stream, "    ====");
    lib_fprintf(stream, "\n");

    for (SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
      char buffer[256];
      for (unsigned int i = first; i < end; ++i) {
        const SdsEventHandleRecord *event = get_act_handle(i);
        lib_fprintf(stream, "%s,", format_frequency_count(count_invariant_uses(event, owner), buffer));
      }
      const char *name = format_source_object_name(owner, buffer);
      lib_fprintf(stream, "   = invariant_uses[ %s%s ]\n", owner->owner_flags & SDS_OWNER_VARIANT ? "&" : "", name);
    }
  }
  lib_fflush(stream);
}
