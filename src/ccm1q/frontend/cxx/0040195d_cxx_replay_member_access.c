/* 0040195d cxx_replay_member_access (READ: IDA. Replays deferred access when the saved symbol matches the input. Uses the resolved member, clears the replay flag and consumes the pending member.) */
#include "ccm1q_raw.h"
extern int cxx_replaying_access_check __asm__("DAT_004b7080");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *source, int) __asm__("FUN_00401411");
extern int cxx_deferred_qualified_lookup __asm__("DAT_004b7070");
extern int cxx_deferred_declaring_class __asm__("DAT_004b7084");
extern int cxx_deferred_base_path __asm__("DAT_004b708c");
extern int cxx_deferred_inherited_access __asm__("DAT_004b7088");
extern int cxx_deferred_receiver_type __asm__("DAT_004b7074");
extern int cxx_deferred_static_context __asm__("DAT_004b707c");
extern int cxx_deferred_access_member __asm__("DAT_004b7078");
char __cdecl cxx_replay_member_access(SdsNominalRecordCandidate *pending_member, SdsNominalRecordCandidate *resolved_member) __asm__("FUN_0040195d");

char __cdecl cxx_replay_member_access(SdsNominalRecordCandidate *pending_member, SdsNominalRecordCandidate *resolved_member)
{
  char access_result;

  access_result = (char)(unsigned int)pending_member;
  if ( cxx_deferred_access_member == (int)pending_member )
  {
    cxx_replaying_access_check = 1;
    access_result = cxx_check_member_access(
               resolved_member,
               cxx_deferred_qualified_lookup,
               (SdsNominalRecordCandidate *)cxx_deferred_declaring_class,
               (SdsTypeHeaderCandidate *)cxx_deferred_base_path,
               cxx_deferred_inherited_access,
               (SdsTypeHeaderCandidate *)cxx_deferred_receiver_type,
               cxx_deferred_static_context);
    cxx_replaying_access_check = 0;
  }
  cxx_deferred_access_member = 0;
  return access_result;
}
