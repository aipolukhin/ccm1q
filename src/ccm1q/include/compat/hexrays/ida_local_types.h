#ifndef CCM1Q_IDA_LOCAL_TYPES
#define CCM1Q_IDA_LOCAL_TYPES
typedef struct CPPEH_RECORD CPPEH_RECORD;
typedef struct SDSRuleCandidate SDSRuleCandidate;
typedef struct SdsAddressSymbolPayloadCandidate SdsAddressSymbolPayloadCandidate;
typedef struct SdsBitmapChunkCandidate SdsBitmapChunkCandidate;
typedef struct SdsCacheSnapshotWrapperCandidate SdsCacheSnapshotWrapperCandidate;
typedef struct SdsCompilerActionCandidate SdsCompilerActionCandidate;
typedef struct SdsCompilerBlockCandidate SdsCompilerBlockCandidate;
typedef struct SdsCostPairCandidate SdsCostPairCandidate;
typedef struct SdsDerivationEntryCandidate SdsDerivationEntryCandidate;
typedef struct SdsEventHandleChunkCandidate SdsEventHandleChunkCandidate;
typedef struct SdsEventHandleRecordCandidate SdsEventHandleRecordCandidate;
typedef struct SdsFunctionDescriptorCandidate SdsFunctionDescriptorCandidate;
typedef struct SdsLifetimeMaskBlockCandidate SdsLifetimeMaskBlockCandidate;
typedef struct SdsMatchResultCandidate SdsMatchResultCandidate;
typedef struct SdsNodeCandidate SdsNodeCandidate;
typedef struct SdsNominalRecordCandidate SdsNominalRecordCandidate;
typedef struct SdsReuseEntryCandidate SdsReuseEntryCandidate;
typedef struct SdsRuleCandidate SdsRuleCandidate;
typedef struct SdsSourceBindingCandidate SdsSourceBindingCandidate;
typedef struct SdsSourceBitmapDescriptorCandidate SdsSourceBitmapDescriptorCandidate;
typedef struct SdsSourceBitmapPayloadCandidate SdsSourceBitmapPayloadCandidate;
typedef struct SdsSourceBranchTableCandidate SdsSourceBranchTableCandidate;
typedef struct SdsSourceBranchTargetChunkCandidate SdsSourceBranchTargetChunkCandidate;
typedef struct SdsSourceFlagPayloadCandidate SdsSourceFlagPayloadCandidate;
typedef struct SdsSourceFlowBlockCandidate SdsSourceFlowBlockCandidate;
typedef struct SdsSourceLocationRecordCandidate SdsSourceLocationRecordCandidate;
typedef struct SdsSourceNeighborChunkCandidate SdsSourceNeighborChunkCandidate;
typedef struct SdsSourceOwnerIndexChunkCandidate SdsSourceOwnerIndexChunkCandidate;
typedef struct SdsSourceOwnerListCandidate SdsSourceOwnerListCandidate;
typedef struct SdsSourceRelatedRecordCandidate SdsSourceRelatedRecordCandidate;
typedef struct SdsSourceRewriteUseCandidate SdsSourceRewriteUseCandidate;
typedef struct SdsSourceScopeOwnerCandidate SdsSourceScopeOwnerCandidate;
typedef struct SdsSourceStatementCandidate SdsSourceStatementCandidate;
typedef struct SdsSourceVariableAnalysisCandidate SdsSourceVariableAnalysisCandidate;
typedef struct SdsSpillBookkeepingCandidate SdsSpillBookkeepingCandidate;
typedef struct SdsTypeDescriptorCandidate SdsTypeDescriptorCandidate;
typedef struct SdsTypeHeaderCandidate SdsTypeHeaderCandidate;
typedef struct _COORD _COORD;
typedef struct _EH3_EXCEPTION_REGISTRATION _EH3_EXCEPTION_REGISTRATION;
typedef struct _EXCEPTION_RECORD _EXCEPTION_RECORD;
typedef struct _FILETIME _FILETIME;
typedef struct _FOCUS_EVENT_RECORD _FOCUS_EVENT_RECORD;
typedef struct _INPUT_RECORD _INPUT_RECORD;
typedef struct _KEY_EVENT_RECORD _KEY_EVENT_RECORD;
typedef struct _MENU_EVENT_RECORD _MENU_EVENT_RECORD;
typedef struct _MOUSE_EVENT_RECORD _MOUSE_EVENT_RECORD;
typedef struct _SCOPETABLE_ENTRY _SCOPETABLE_ENTRY;
typedef struct _SECURITY_ATTRIBUTES _SECURITY_ATTRIBUTES;
typedef struct _STARTUPINFOA _STARTUPINFOA;
typedef struct _SYSTEMTIME _SYSTEMTIME;
typedef struct _TIME_ZONE_INFORMATION _TIME_ZONE_INFORMATION;
typedef struct _WIN32_FIND_DATAA _WIN32_FIND_DATAA;
typedef struct _WINDOW_BUFFER_SIZE_RECORD _WINDOW_BUFFER_SIZE_RECORD;
typedef struct _cpinfo _cpinfo;
typedef struct _iobuf _iobuf;
typedef struct _stat32 _stat32;
typedef struct ccm1q_action_candidate ccm1q_action_candidate;
typedef struct ccm1q_derivation_entry_candidate ccm1q_derivation_entry_candidate;
typedef struct ccm1q_node_candidate ccm1q_node_candidate;
typedef struct ccm1q_options_header_candidate ccm1q_options_header_candidate;
typedef struct ccm1q_owner_candidate ccm1q_owner_candidate;
typedef struct ccm1q_rule_candidate ccm1q_rule_candidate;
typedef struct ccm1q_scanner_token_view ccm1q_scanner_token_view;
typedef struct ccm1q_source_symbol_candidate ccm1q_source_symbol_candidate;
typedef struct ccm1q_type_header_candidate ccm1q_type_header_candidate;
typedef struct tm tm;
typedef struct _EXCEPTION_POINTERS EXCEPTION_POINTERS;
#define __int8 char
#define __int16 short
#define __int32 int
#define __int64 long long

struct _EXCEPTION_RECORD;
struct _iobuf;
struct SdsDerivationEntryCandidate;
struct SdsSourceScopeOwnerCandidate;
struct SdsCacheSnapshotWrapperCandidate;
struct SdsCompilerActionCandidate;
struct SdsBitmapChunkCandidate;
struct SdsSourceRewriteUseCandidate;
struct SdsSourceOwnerIndexChunkCandidate;
struct SdsSourceRelatedRecordCandidate;
struct SdsSourceNeighborChunkCandidate;
struct SdsSourceBranchTargetChunkCandidate;
struct SdsSourceBranchTableCandidate;

/* 1 */
struct _SCOPETABLE_ENTRY
{
  int EnclosingLevel;
  void *FilterFunc;
  void *HandlerFunc;
};

/* 2 */
typedef void *PVOID;

/* 3 */
typedef unsigned int DWORD;

/* 4 */
typedef struct _SCOPETABLE_ENTRY *PSCOPETABLE_ENTRY;

/* 5 */
struct _EH3_EXCEPTION_REGISTRATION
{
  struct _EH3_EXCEPTION_REGISTRATION *Next;
  PVOID ExceptionHandler;
  PSCOPETABLE_ENTRY ScopeTable;
  DWORD TryLevel;
};

/* 6 */
typedef struct _EH3_EXCEPTION_REGISTRATION EH3_EXCEPTION_REGISTRATION;

/* 7 */
typedef struct _EH3_EXCEPTION_REGISTRATION *PEH3_EXCEPTION_REGISTRATION;

/* 8 */
struct CPPEH_RECORD
{
  DWORD old_esp;
  EXCEPTION_POINTERS *exc_ptr;
  struct _EH3_EXCEPTION_REGISTRATION registration;
};

/* 9 */
typedef unsigned int UINT;

/* 10 */
typedef void *LPVOID;

/* 12 */
typedef unsigned int ULONG_PTR;

/* 11 */
typedef ULONG_PTR SIZE_T;

/* 13 */
typedef char CHAR;

/* 14 */
typedef CHAR *LPSTR;

/* 16 */
typedef unsigned __int16 WORD;

/* 20 */
typedef int BOOL;

/* 23 */
typedef unsigned __int16 wchar_t;

/* 22 */
typedef wchar_t WCHAR;

/* 21 */

/* 19 */
struct _KEY_EVENT_RECORD
{
  BOOL bKeyDown;
  WORD wRepeatCount;
  WORD wVirtualKeyCode;
  WORD wVirtualScanCode;
  union
  {
    WCHAR UnicodeChar;
    CHAR AsciiChar;
  } uChar;
  DWORD dwControlKeyState;
};

/* 18 */
typedef struct _KEY_EVENT_RECORD KEY_EVENT_RECORD;

/* 28 */
typedef __int16 SHORT;

/* 27 */
struct _COORD
{
  SHORT X;
  SHORT Y;
};

/* 26 */
typedef struct _COORD COORD;

/* 25 */
struct _MOUSE_EVENT_RECORD
{
  COORD dwMousePosition;
  DWORD dwButtonState;
  DWORD dwControlKeyState;
  DWORD dwEventFlags;
};

/* 24 */
typedef struct _MOUSE_EVENT_RECORD MOUSE_EVENT_RECORD;

/* 30 */
struct _WINDOW_BUFFER_SIZE_RECORD
{
  COORD dwSize;
};

/* 29 */
typedef struct _WINDOW_BUFFER_SIZE_RECORD WINDOW_BUFFER_SIZE_RECORD;

/* 32 */
struct _MENU_EVENT_RECORD
{
  UINT dwCommandId;
};

/* 31 */
typedef struct _MENU_EVENT_RECORD MENU_EVENT_RECORD;

/* 34 */
struct _FOCUS_EVENT_RECORD
{
  BOOL bSetFocus;
};

/* 33 */
typedef struct _FOCUS_EVENT_RECORD FOCUS_EVENT_RECORD;

/* 17 */

/* 15 */
struct _INPUT_RECORD
{
  WORD EventType;
  union
  {
    KEY_EVENT_RECORD KeyEvent;
    MOUSE_EVENT_RECORD MouseEvent;
    WINDOW_BUFFER_SIZE_RECORD WindowBufferSizeEvent;
    MENU_EVENT_RECORD MenuEvent;
    FOCUS_EVENT_RECORD FocusEvent;
  } Event;
};

/* 35 */
typedef const CHAR *LPCSTR;

/* 37 */
typedef unsigned __int8 BYTE;

/* 36 */
struct _cpinfo
{
  UINT MaxCharSize;
  BYTE DefaultChar[2];
  BYTE LeadByte[12];
};

/* 39 */
typedef BYTE *LPBYTE;

/* 40 */
typedef void *HANDLE;

/* 38 */
struct _STARTUPINFOA
{
  DWORD cb;
  LPSTR lpReserved;
  LPSTR lpDesktop;
  LPSTR lpTitle;
  DWORD dwX;
  DWORD dwY;
  DWORD dwXSize;
  DWORD dwYSize;
  DWORD dwXCountChars;
  DWORD dwYCountChars;
  DWORD dwFillAttribute;
  DWORD dwFlags;
  WORD wShowWindow;
  WORD cbReserved2;
  LPBYTE lpReserved2;
  HANDLE hStdInput;
  HANDLE hStdOutput;
  HANDLE hStdError;
};

/* 41 */
typedef DWORD LCID;

/* 42 */
typedef WORD *LPWORD;

/* 43 */
typedef const void *LPCVOID;

/* 44 */
typedef int LONG;

/* 45 */
struct _SYSTEMTIME
{
  WORD wYear;
  WORD wMonth;
  WORD wDayOfWeek;
  WORD wDay;
  WORD wHour;
  WORD wMinute;
  WORD wSecond;
  WORD wMilliseconds;
};

/* 46 */
struct _SECURITY_ATTRIBUTES
{
  DWORD nLength;
  LPVOID lpSecurityDescriptor;
  BOOL bInheritHandle;
};

/* 48 */
typedef struct _SYSTEMTIME SYSTEMTIME;

/* 47 */
struct _TIME_ZONE_INFORMATION
{
  LONG Bias;
  WCHAR StandardName[32];
  SYSTEMTIME StandardDate;
  LONG StandardBias;
  WCHAR DaylightName[32];
  SYSTEMTIME DaylightDate;
  LONG DaylightBias;
};

/* 49 */
typedef const CHAR *PCNZCH;

/* 50 */
typedef WCHAR *LPWSTR;

/* 51 */
typedef const WCHAR *PCNZWCH;

/* 52 */
typedef const WCHAR *LPCWCH;

/* 54 */
typedef struct _EXCEPTION_RECORD EXCEPTION_RECORD;

/* 53 */
typedef EXCEPTION_RECORD *PEXCEPTION_RECORD;

/* 55 */
struct _EXCEPTION_RECORD
{
  DWORD ExceptionCode;
  DWORD ExceptionFlags;
  struct _EXCEPTION_RECORD *ExceptionRecord;
  PVOID ExceptionAddress;
  DWORD NumberParameters;
  ULONG_PTR ExceptionInformation[15];
};

/* 58 */
struct _FILETIME
{
  DWORD dwLowDateTime;
  DWORD dwHighDateTime;
};

/* 57 */
typedef struct _FILETIME FILETIME;

/* 56 */
struct _WIN32_FIND_DATAA
{
  DWORD dwFileAttributes;
  FILETIME ftCreationTime;
  FILETIME ftLastAccessTime;
  FILETIME ftLastWriteTime;
  DWORD nFileSizeHigh;
  DWORD nFileSizeLow;
  DWORD dwReserved0;
  DWORD dwReserved1;
  CHAR cFileName[260];
  CHAR cAlternateFileName[14];
};

/* 59 */
typedef unsigned __int16 wint_t;

/* 60 */
typedef unsigned int size_t;

/* 61 */
typedef struct _iobuf FILE;

/* 62 */
struct _iobuf
{
  char *_ptr;
  int _cnt;
  char *_base;
  int _flag;
  int _file;
  int _charbuf;
  int _bufsiz;
  char *_tmpfname;
};

/* 63 */
typedef int (__cdecl *_CoreCrtNonSecureSearchSortCompareFunction)(const void *, const void *);

/* 64 */
typedef void (__cdecl *_crt_signal_t)(int);

/* 65 */
typedef int __time32_t;

/* 67 */
typedef unsigned int _dev_t;

/* 68 */
typedef unsigned __int16 _ino_t;

/* 69 */
typedef int _off_t;

/* 66 */
#pragma pack(push, 8)
struct _stat32
{
  _dev_t st_dev;
  _ino_t st_ino;
  unsigned __int16 st_mode;
  __int16 st_nlink;
  __int16 st_uid;
  __int16 st_gid;
  _dev_t st_rdev;
  _off_t st_size;
  __time32_t st_atime;
  __time32_t st_mtime;
  __time32_t st_ctime;
};
#pragma pack(pop)

/* 70 */
#pragma pack(push, 8)
struct tm
{
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
};
#pragma pack(pop)

/* 71 */
struct SDSRuleCandidate
{
  unsigned int type_class_mask;
  unsigned __int8 type_subselector;
  unsigned __int8 node_opcode;
  unsigned __int8 opcode_dependent_aux;
  unsigned __int8 availability_selector;
  SDSRuleCandidate **left_rule_list;
  SDSRuleCandidate **right_rule_list;
  char *template_text;
  unsigned int field_14_unknown;
};

/* 72 */
struct SdsTypeHeaderCandidate
{
  unsigned __int8 kind_qualifiers;
  unsigned __int8 derivation_count;
  __int16 derivation_index;
  SdsDerivationEntryCandidate *derivation_table;
};

/* 79 */
struct SdsDerivationEntryCandidate
{
  int kind_or_flags;
  unsigned int polymorphic_payload;
};

/* 73 */
struct SdsNodeCandidate
{
  SdsTypeHeaderCandidate type_header;
  unsigned __int16 flags_candidate;
  unsigned __int8 opcode;
  unsigned __int8 unknown_0b;
  unsigned int rewrite_owner_0c;
  unsigned int pending_effects_10;
  unsigned int source_use_14;
  unsigned int unknown_18;
  unsigned int value_or_left_1c;
  unsigned int value_hi_or_right_20;
  unsigned int flags_or_third_24;
  unsigned int unknown_28;
  unsigned int preserved_type_class_or_unknown_2c;
};

/* 74 */
struct SdsRuleCandidate
{
  unsigned int type_class_mask;
  unsigned __int8 type_subselector;
  unsigned __int8 node_opcode;
  unsigned __int8 opcode_dependent_aux;
  unsigned __int8 temporary_selector_or_busy_preserve;
  struct SdsRuleCandidate **left_rule_list;
  struct SdsRuleCandidate **right_rule_list;
  const char *template_pointer;
  unsigned int unknown_14;
};

/* 75 */
struct SdsMatchResultCandidate
{
  char *expansion;
  unsigned int unknown_04;
  unsigned int register_mask;
  SdsTypeHeaderCandidate matched_type;
  SdsNodeCandidate *deferred_node;
  SdsRuleCandidate *deferred_rule;
  __int16 affinity_score;
  __int16 destructive_flag;
};

/* 76 */
struct SdsReuseEntryCandidate
{
  struct SdsReuseEntryCandidate *next;
  struct SdsReuseEntryCandidate *previous;
  __int16 register_id;
  signed __int8 memory_class;
  unsigned __int8 unknown_0b;
  SdsNodeCandidate *expression;
  unsigned int dependency_mask;
};

/* 77 */
struct SdsSourceBindingCandidate
{
  struct SdsSourceBindingCandidate *next_in_cost_order;
  struct SdsSourceBindingCandidate *next_in_owner_list_candidate;
  struct SdsSourceBindingCandidate *group_member_chain_08;
  struct SdsSourceBindingCandidate *alias_next_candidate;
  struct SdsSourceBindingCandidate *pending_next_10;
  struct SdsSourceBindingCandidate *previous_in_cost_order;
  SdsSourceScopeOwnerCandidate *scope_or_alias_owner_candidate;
  SdsBitmapChunkCandidate *related_record_bitmap_1c;
  struct SdsSourceBindingCandidate *redirect_binding_20;
  unsigned int ordinal_index_24;
  unsigned int unsigned_cost_tie_28;
  SdsBitmapChunkCandidate *statement_index_bitmap_2c;
  unsigned __int8 binding_flags;
  signed __int8 cost_kind_31;
  unsigned __int8 unknown_32[2];
  struct SdsSourceBindingCandidate *cost_parent_chain_34;
  int cost_count_38;
  int cost_count_3c;
  int cost_scale_40;
  int cost_scale_44;
  int weighted_score_48;
  int surplus_4c;
  int surplus_50;
  unsigned int opaque_grouping_key_54;
  unsigned int location_value;
  unsigned __int8 location_class;
};

/* 82 */
struct SdsSourceScopeOwnerCandidate
{
  struct SdsSourceScopeOwnerCandidate *next_in_source_owner_list_00;
  unsigned int unknown_04;
  struct SdsSourceScopeOwnerCandidate *next_in_identity_bucket_08;
  SdsNodeCandidate *promotion_expression_0c;
  unsigned int opaque_expression_identity_10;
  unsigned __int8 binding_success_flags_14;
  unsigned __int8 unknown_15[3];
  unsigned int location_event_index_18;
  unsigned int opaque_ordinal_1c;
  unsigned int membership_index_20;
  void *source_analysis_or_payload_24;
  unsigned int memory_alias_class_28;
  int selected_register_2c;
  signed __int8 source_cost_kind_30;
  unsigned __int8 unknown_31[3];
  struct SdsSourceScopeOwnerCandidate *parent_cost_owner_34;
  int cost_scale_first_38;
  int cost_scale_second_3c;
  unsigned int unknown_40;
  unsigned int guarded_source_value_44;
  unsigned int opaque_grouping_key_48;
  unsigned int unknown_4c;
  struct SdsSourceRelatedRecordCandidate *related_records_50;
  SdsBitmapChunkCandidate *related_record_mask_54;
  struct SdsSourceBindingCandidate *first_binding_58;
  struct SdsSourceBindingCandidate *second_binding_5c;
  unsigned int unknown_60;
};

/* 96 */
struct SdsBitmapChunkCandidate
{
  struct SdsBitmapChunkCandidate *next;
  unsigned int word_count;
  unsigned int first_word;
};

/* 105 */
struct SdsSourceRelatedRecordCandidate
{
  struct SdsSourceRelatedRecordCandidate *next;
  unsigned int record_index_04;
  SdsSourceScopeOwnerCandidate *owner_08;
  unsigned int saved_context_value_0c;
  void *current_context_10;
  signed __int8 status_14;
  unsigned __int8 unknown_15[3];
};

/* 78 */
struct SdsLifetimeMaskBlockCandidate
{
  struct SdsLifetimeMaskBlockCandidate *next;
  unsigned __int16 slot_count;
  unsigned __int8 event_flags_and_unknown_padding[114];
  int first_slot_stack_offset;
  unsigned int first_slot_mask;
  int second_slot_stack_offset;
};

/* 80 */
struct SdsSourceVariableAnalysisCandidate
{
  void *location_records_or_unknown_00;
  unsigned int storage_value_04;
  unsigned int flags_08;
  unsigned __int8 unknown_0c[8];
  signed __int8 storage_class_14;
  unsigned __int8 unknown_15[3];
  SdsTypeHeaderCandidate type_header;
  unsigned __int8 unknown_20[8];
  int parameter_offset_28;
  unsigned __int8 unknown_2c[4];
  char name_prefix_30[1];
};

/* 81 */
struct SdsTypeDescriptorCandidate
{
  unsigned __int8 unknown_00[4];
  unsigned int size_04;
  unsigned __int8 flags_08;
  unsigned __int8 unknown_09[2];
  unsigned __int8 pointer_storage_flags_0b;
  unsigned __int8 unknown_0c[12];
  SdsTypeHeaderCandidate alias_type_18;
};

/* 83 */
struct SdsNominalRecordCandidate
{
  struct SdsNominalRecordCandidate *next;
  unsigned __int8 flags_04;
  unsigned __int8 unknown_05;
  unsigned __int8 flags_06;
  unsigned __int8 unknown_07;
  unsigned int flags_08;
  union {
    unsigned __int8 unknown_0c[8];
    struct {
      unsigned int generated_label_0c;
      unsigned short lookup_scope_10;
      /* Selected by record kind and the phase that owns this record. */
      union {
        unsigned short default_argument_slot_12;
        unsigned short constructor_initializer_slot_12;
        unsigned short saved_token_position_12;
        unsigned short virtual_cast_group_12;
        unsigned short virtual_method_index_12;
        unsigned short anonymous_union_path_12;
      };
    };
  };
  signed __int8 record_class_14;
  union {
    unsigned __int8 unknown_15[3];
    signed __int8 declared_linkage_15;
  };
  SdsTypeHeaderCandidate type_header_18;
  union {
    unsigned __int8 unknown_20[16];
    struct {
      unsigned __int8 nominal_linkage_data_20[12];
      unsigned int declaration_block_scope_2c;
    };
  };
  char name_prefix_30[1];
};

/* 84 */
struct SdsCostPairCandidate
{
  int first;
  int second;
};

/* 85 */
struct SdsCompilerBlockCandidate
{
  struct SdsCompilerBlockCandidate *next;
  unsigned int flags_04;
  unsigned int incoming_branches_08;
  unsigned int emission_label_0c;
  SdsCompilerActionCandidate *action_list_10;
  unsigned __int8 unknown_14[8];
  void *source_context_1c;
  SdsCacheSnapshotWrapperCandidate *cache_snapshot_20;
  unsigned __int8 branch_kind_24;
  unsigned __int8 unknown_25[3];
  struct SdsCompilerBlockCandidate *target_block_28;
};

/* 87 */
struct SdsCompilerActionCandidate
{
  struct SdsCompilerActionCandidate *next;
  struct SdsCompilerActionCandidate *previous;
  unsigned int unknown_08;
  unsigned int polymorphic_0c;
  unsigned int polymorphic_10;
  unsigned __int8 flags_14;
  unsigned __int8 kind_15;
  unsigned __int8 unknown_16[2];
  unsigned int polymorphic_payload_18;
  /* The action kind at +0x15 selects the payload. See 004479d4 and 0047238a. */
  union {
    unsigned int last_asm_text_record_1c;
    unsigned int home_register_1c;
    unsigned int home_stack_offset_1c;
    unsigned int string_alignment_1c;
    unsigned int integer_value_1c;
    unsigned int first_float_word_1c;
    unsigned int padding_bytes_1c;
    unsigned int address_size_1c;
    unsigned int label_alignment_1c;
    unsigned int space_export_word_1c;
  };
  unsigned int sequence_or_payload_20;
  union {
    unsigned int data_text_address_24;
    unsigned int float_size_24;
    unsigned int space_size_24;
  };
  unsigned int space_name_address_28;
};

_Static_assert(__builtin_offsetof(SdsNominalRecordCandidate, default_argument_slot_12) == 0x12,
               "nominal record slot");
_Static_assert(__builtin_offsetof(SdsNominalRecordCandidate, declared_linkage_15) == 0x15,
               "nominal record linkage");
_Static_assert(__builtin_offsetof(SdsCompilerActionCandidate, first_float_word_1c) == 0x1c &&
               __builtin_offsetof(SdsCompilerActionCandidate, sequence_or_payload_20) == 0x20 &&
               __builtin_offsetof(SdsCompilerActionCandidate, data_text_address_24) == 0x24 &&
               sizeof(SdsCompilerActionCandidate) == 0x2c, "compiler action payload layout");

enum SdsCompilerActionFlags {
  SDS_ACTION_DEBUG_SYMBOL = 0x01,
  SDS_ACTION_FOLD = 0x02,
  SDS_ACTION_SPLIT = 0x04
};

/* 86 */
struct SdsCacheSnapshotWrapperCandidate
{
  SdsReuseEntryCandidate *head;
  int references;
};

/* 88 */
struct SdsEventHandleRecordCandidate
{
  unsigned __int8 unknown_00[8];
  struct SdsEventHandleRecordCandidate *predecessor_candidate_08;
  struct SdsCompilerBlockCandidate *owner_0c;
  SdsCompilerActionCandidate **action_boundary_slot_10;
  unsigned int unknown_14;
  unsigned int kind5_boundary_guard_18;
  struct SdsSourceRewriteUseCandidate *source_rewrite_uses_1c;
};

/* 100 */
struct SdsSourceRewriteUseCandidate
{
  struct SdsSourceRewriteUseCandidate *next;
  void *context_handle_04;
  unsigned int phase_data_08;
  unsigned int polymorphic_0c;
  void *owner_identity_10;
  SdsSourceBindingCandidate *variant_binding_14;
  SdsSourceBindingCandidate *invariant_binding_18;
  struct SdsSourceOwnerIndexChunkCandidate *record_indices_1c;
  unsigned __int8 routing_flag_20;
  unsigned __int8 routing_flag_21;
  unsigned __int8 routing_flag_22;
  unsigned __int8 definition_then_use_count_23;
  unsigned __int8 multiplicity_24;
  signed __int8 class_use_counter_25;
  unsigned __int8 class_definition_count_26;
  signed __int8 class_use_counter_27;
};

/* 104 */
struct SdsSourceOwnerIndexChunkCandidate
{
  struct SdsSourceOwnerIndexChunkCandidate *next;
  int count;
  unsigned int first_owner_index_08;
};

/* 89 */
struct SdsEventHandleChunkCandidate
{
  struct SdsEventHandleChunkCandidate *next;
  unsigned __int16 count;
  unsigned __int16 unknown_06;
  SdsEventHandleRecordCandidate *first_entry;
};

/* 90 */
struct SdsAddressSymbolPayloadCandidate
{
  unsigned __int8 unknown_00[8];
  unsigned __int8 flags_08;
  unsigned __int8 unknown_09[3];
  unsigned int nonzero_guard_0c;
  unsigned __int8 unknown_10[32];
  signed __int8 special_guard_30;
};

/* 91 */
struct SdsSourceFlagPayloadCandidate
{
  unsigned __int8 unknown_00[8];
  unsigned int flags_08;
};

/* 92 */
struct SdsSourceOwnerListCandidate
{
  struct SdsSourceOwnerListCandidate *next;
  unsigned __int8 unknown_04[16];
  unsigned __int8 flags_14;
  unsigned __int8 unknown_15[11];
  unsigned int sentinel_guard_20;
  SdsSourceFlagPayloadCandidate *flag_payload_24;
  unsigned __int8 unknown_28[48];
  SdsSourceBindingCandidate *binding_head_58;
  SdsSourceBindingCandidate *binding_head_5c;
};

/* 93 */
typedef SdsSourceRewriteUseCandidate SdsSourceUseRecordCandidate;

/* 94 */
struct SdsSourceStatementCandidate
{
  unsigned int unknown_00;
  struct SdsSourceStatementCandidate *next_04;
  struct SdsSourceStatementCandidate *previous_08;
  void *block_candidate_0c;
  void *action_or_phase_payload_10;
  unsigned int unknown_14;
  unsigned int statement_index_18;
  SdsSourceUseRecordCandidate *use_head_1c;
  SdsBitmapChunkCandidate *related_record_mask_20;
  SdsBitmapChunkCandidate *related_record_mask_24;
  SdsBitmapChunkCandidate *local_record_mask_28;
  SdsBitmapChunkCandidate *local_record_mask_2c;
  SdsBitmapChunkCandidate *owner_membership_30;
  SdsBitmapChunkCandidate *owner_membership_34;
  SdsBitmapChunkCandidate *secondary_mask_38;
  SdsBitmapChunkCandidate *secondary_mask_3c;
};

/* 95 */
struct SdsSourceFlowBlockCandidate
{
  struct SdsSourceFlowBlockCandidate *next;
  unsigned int flags_04;
  unsigned __int8 unknown_08[16];
  SdsSourceStatementCandidate *statement_head_18;
  SdsSourceStatementCandidate *last_statement_or_phase_pointer_1c;
  unsigned int unknown_20;
  unsigned __int8 branch_marker_24;
  unsigned __int8 unknown_25[3];
  struct SdsSourceFlowBlockCandidate *branch_target_28;
  unsigned __int8 unknown_2c[8];
  SdsSourceBranchTableCandidate *branch_table_34;
  unsigned int sequence_number_38;
  unsigned int relation_index_3c;
  struct SdsSourceFlowBlockCandidate *next_in_global_flow_chain_40;
  struct SdsSourceFlowBlockCandidate *next_in_reverse_flow_chain_44;
  unsigned int unknown_48;
  struct SdsSourceFlowBlockCandidate *ancestor_4c;
  unsigned __int8 unknown_50[8];
  int signed_relation_order_58;
  SdsBitmapChunkCandidate *relation_mask_5c;
  SdsSourceNeighborChunkCandidate *neighbor_chunks_60;
  SdsBitmapChunkCandidate *record_in_64;
  SdsBitmapChunkCandidate *record_out_68;
  SdsBitmapChunkCandidate *record_mask_6c;
  SdsBitmapChunkCandidate *record_mask_70;
  SdsBitmapChunkCandidate *variable_in_74;
  SdsBitmapChunkCandidate *variable_out_78;
  SdsBitmapChunkCandidate *secondary_mask_7c;
  SdsBitmapChunkCandidate *secondary_mask_80;
  struct SdsSourceFlowBlockCandidate *worklist_next_84;
  unsigned int unknown_88;
  unsigned int weighted_count_or_ancestor_rank_8c;
};

/* 108 */
struct SdsSourceBranchTableCandidate
{
  unsigned int unknown_00;
  SdsSourceBranchTargetChunkCandidate *targets_04;
};

/* 106 */
struct SdsSourceNeighborChunkCandidate
{
  struct SdsSourceNeighborChunkCandidate *next;
  unsigned __int16 count;
  unsigned __int16 unknown_06;
  struct SdsSourceFlowBlockCandidate *first_neighbor_08;
};

/* 107 */
struct SdsSourceBranchTargetChunkCandidate
{
  struct SdsSourceBranchTargetChunkCandidate *next;
  int count;
  unsigned int first_unconsumed_value_08;
  struct SdsSourceFlowBlockCandidate *first_target_0c;
};

/* 97 */
struct SdsSpillBookkeepingCandidate
{
  struct SdsSpillBookkeepingCandidate *next;
  struct SdsSpillBookkeepingCandidate *previous;
  int before_position_08;
  int after_position_0c;
  int stack_offset_10;
  int stack_delta_14;
};

/* 98 */
struct SdsFunctionDescriptorCandidate
{
  void *formal_records_or_unknown_00;
  unsigned int flags_and_argument_count_04;
  unsigned __int8 unknown_08[8];
  unsigned __int16 unknown_parameter_state_10;
};

/* 99 */
struct SdsSourceLocationRecordCandidate
{
  struct SdsSourceLocationRecordCandidate *next;
  unsigned int packed_location_04;
  unsigned __int8 unknown_08[12];
  signed __int8 record_class_14;
  unsigned __int8 unknown_15[23];
  unsigned int event_position_2c;
};

/* 101 */
struct SdsSourceBitmapDescriptorCandidate
{
  unsigned __int8 unknown_00[16];
  SdsBitmapChunkCandidate *bitmap_10;
  unsigned int context_count_14;
};

/* 102 */
struct SdsSourceBitmapPayloadCandidate
{
  unsigned __int8 unknown_00[8];
  unsigned __int8 flags_08;
  unsigned __int8 unknown_09[35];
  SdsSourceBitmapDescriptorCandidate *descriptor_2c;
};

/* 103 */
typedef SdsSourceNeighborChunkCandidate SdsSourceSuccessorChunkCandidate;

/* 109 */
typedef unsigned __int8 ccm1q_u8;

/* 110 */
typedef unsigned __int16 ccm1q_u16;

/* 111 */
typedef unsigned int ccm1q_u32;

/* 112 */
typedef __int16 ccm1q_i16;

/* 113 */
typedef int ccm1q_i32;

/* 114 */
typedef signed __int8 ccm1q_i8;

/* 115 */
#pragma pack(push, 4)
struct ccm1q_derivation_entry_candidate
{
  ccm1q_i32 kind_or_flags_00;
  ccm1q_u32 payload_04;
};
#pragma pack(pop)

/* 116 */
#pragma pack(push, 4)
struct ccm1q_type_header_candidate
{
  ccm1q_u8 kind_qualifiers_00;
  ccm1q_u8 derivation_count_01;
  ccm1q_i16 derivation_index_02;
  ccm1q_derivation_entry_candidate *derivation_table_04;
};
#pragma pack(pop)

/* 117 */
enum $79E948603A3751AF4FDEC066A8F63E9F
{
  CCM1Q_TYPE_BASE_MASK = 0xF,
  CCM1Q_TYPE_UNSIGNED = 0x20,
  CCM1Q_TYPE_CONST = 0x40,
  CCM1Q_TYPE_VOLATILE = 0x80,
};

/* 118 */
#pragma pack(push, 4)
struct ccm1q_node_candidate
{
  ccm1q_type_header_candidate type_00;
  ccm1q_u16 flags_08;
  ccm1q_u8 opcode_0a;
  ccm1q_u8 unknown_0b;
  ccm1q_u32 source_or_rewrite_0c;
  union { ccm1q_u32 pending_effects_10; ccm1q_u32 unknown_10; };
  union { ccm1q_u32 source_use_14; ccm1q_u32 unknown_14; };
  ccm1q_u32 unknown_18;
  ccm1q_u32 value_or_left_1c;
  ccm1q_u32 high_or_right_20;
  ccm1q_u32 third_or_mode_24;
  ccm1q_u32 context_dependent_28;
  ccm1q_u32 saved_type_class_or_unknown_2c;
};
#pragma pack(pop)

/* 119 */
#pragma pack(push, 4)
struct ccm1q_action_candidate
{
  struct ccm1q_action_candidate *next_00;
  struct ccm1q_action_candidate *previous_04;
  ccm1q_u32 unknown_08;
  ccm1q_u32 polymorphic_0c;
  ccm1q_u32 polymorphic_10;
  ccm1q_u8 flags_14;
  ccm1q_u8 kind_15;
  ccm1q_u8 unknown_16[2];
  ccm1q_u32 payload_18;
  ccm1q_u32 unknown_1c;
  ccm1q_u32 sequence_or_payload_20;
  ccm1q_u32 unknown_24;
  ccm1q_u32 unknown_28;
};
#pragma pack(pop)

/* 120 */
#pragma pack(push, 4)
struct ccm1q_owner_candidate
{
  struct ccm1q_owner_candidate *next_00;
  ccm1q_u32 unknown_04;
  struct ccm1q_owner_candidate *identity_next_08;
  ccm1q_node_candidate *promotion_expression_0c;
  ccm1q_u32 expression_identity_10;
  ccm1q_u8 binding_flags_14;
  ccm1q_u8 unknown_15[3];
  ccm1q_u32 event_index_18;
  ccm1q_u32 ordinal_1c;
  ccm1q_u32 membership_20;
  void *source_analysis_or_payload_24;
  ccm1q_u32 guarded_alias_class_28;
  ccm1q_i32 selected_register_2c;
  ccm1q_i8 source_cost_kind_30;
  ccm1q_u8 unknown_31[3];
  struct ccm1q_owner_candidate *cost_parent_34;
  ccm1q_i32 cost_scale_first_38;
  ccm1q_i32 cost_scale_second_3c;
  ccm1q_u32 unknown_40;
  ccm1q_u32 guarded_source_value_44;
  ccm1q_u32 register_set_or_grouping_key_48;
  ccm1q_u32 unknown_4c;
  void *related_records_50;
  void *related_record_mask_54;
  void *first_binding_58;
  void *second_binding_5c;
  ccm1q_u32 unknown_60;
};
#pragma pack(pop)

/* 121 */
#pragma pack(push, 4)
struct ccm1q_scanner_token_view
{
  ccm1q_u16 token_00;
  ccm1q_u16 spelling_length_02;
  ccm1q_u8 unknown_04[12];
  char spelling_10[1];
};
#pragma pack(pop)

/* 122 */
#pragma pack(push, 4)
struct ccm1q_source_symbol_candidate
{
  void *next_00;
  ccm1q_u32 payload_04;
  ccm1q_u32 flags_08;
  ccm1q_u8 unknown_0c[4];
  ccm1q_u16 scope_id_10;
  ccm1q_u16 auxiliary_12;
  ccm1q_i8 record_class_14;
  ccm1q_u8 context_tag_15;
  ccm1q_u8 unknown_16[2];
  ccm1q_type_header_candidate type_18;
  struct ccm1q_source_symbol_candidate *hash_next_20;
  ccm1q_u8 unknown_24[8];
  ccm1q_u32 declaration_context_2c;
  char name_30[1];
};
#pragma pack(pop)

/* 123 */
#pragma pack(push, 4)
struct ccm1q_rule_candidate
{
  ccm1q_u32 type_class_mask_00;
  ccm1q_u8 type_selector_04;
  ccm1q_u8 node_opcode_05;
  ccm1q_u8 opcode_aux_06;
  ccm1q_u8 temporary_selector_07;
  struct ccm1q_rule_candidate **left_rules_08;
  struct ccm1q_rule_candidate **right_rules_0c;
  const char *template_10;
  ccm1q_u32 unknown_14;
};
#pragma pack(pop)

/* 124 */
#pragma pack(push, 4)
struct ccm1q_options_header_candidate
{
  ccm1q_u8 unknown_00[80];
  ccm1q_u8 policy_50;
  ccm1q_u8 unknown_51[17];
  ccm1q_u8 option_62;
  ccm1q_u8 unknown_63[25];
  ccm1q_u32 magic_7c;
};
#pragma pack(pop)

/* 125 */
enum $93C0226139AC58A57BD623D5EB951D86
{
  CCM1Q_OPTIONS_MAGIC = 0x13371512,
};


#endif
