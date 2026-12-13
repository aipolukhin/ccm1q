#include "compiler_abi.h"
#include "goto_labels.h"

void cxx_note_defined_goto(const SdsGotoLabel *label_record, unsigned int statement_flags)
{
    (void)label_record;
    (void)statement_flags;
}
