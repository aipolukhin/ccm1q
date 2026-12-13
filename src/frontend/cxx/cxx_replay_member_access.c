/* Replays deferred access when the saved symbol matches the input. Uses the resolved member, clears the replay flag and consumes the pending member. */
#include "compiler_abi.h"
extern int cxx_replaying_access_check;
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *source, int);
extern int cxx_deferred_qualified_lookup;
extern int cxx_deferred_declaring_class;
extern int cxx_deferred_base_path;
extern int cxx_deferred_inherited_access;
extern int cxx_deferred_receiver_type;
extern int cxx_deferred_static_context;
extern int cxx_deferred_access_member;
char __cdecl cxx_replay_member_access(SdsSymbol *pending_member, SdsSymbol *resolved_member);

char __cdecl cxx_replay_member_access(SdsSymbol *pending_member, SdsSymbol *resolved_member)
{
  char access_result;

  access_result = (char)(unsigned int)pending_member;
  if ( cxx_deferred_access_member == (int)pending_member )
  {
    cxx_replaying_access_check = 1;
    access_result = cxx_check_member_access(
               resolved_member,
               cxx_deferred_qualified_lookup,
               (SdsSymbol *)cxx_deferred_declaring_class,
               (SdsTypeHeader *)cxx_deferred_base_path,
               cxx_deferred_inherited_access,
               (SdsTypeHeader *)cxx_deferred_receiver_type,
               cxx_deferred_static_context);
    cxx_replaying_access_check = 0;
  }
  cxx_deferred_access_member = 0;
  return access_result;
}
