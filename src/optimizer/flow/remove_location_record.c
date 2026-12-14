#include "compiler_abi.h"
#include "flow_lists.h"
#include "driver_diagnostics.h"
#include "symbol_kinds.h"

extern char str_remove_life[];
void remove_location_record(SdsSourceVariableAnalysis *variable, SdsSourceLocationRecord *record)
{
  SdsSourceLocationRecord **link = &variable->object_pieces;
  SdsSourceLocationRecord *piece = *link;

  while (piece->record_class == SDS_SYMBOL_OBJECT_PIECE && piece != record) {
    link = &piece->next;
    piece = *link;
  }
  if (piece != record)
    report_internal_error(str_remove_life);
  *link = piece->next;
  --variable->storage_value;
}
