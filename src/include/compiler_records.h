#ifndef CCM1Q_COMPILER_RECORDS
#define CCM1Q_COMPILER_RECORDS
typedef struct CPPEH_RECORD CPPEH_RECORD;
typedef struct SdsBitmapChunk SdsBitmapChunk;
typedef struct SdsReuseSnapshot SdsReuseSnapshot;
typedef struct SdsAction SdsAction;
typedef struct SdsAsmTextRecord SdsAsmTextRecord;
typedef struct SdsBasicBlock SdsBasicBlock;
typedef struct SdsCostPair SdsCostPair;
typedef struct SdsDerivationEntry SdsDerivationEntry;
typedef struct SdsEventHandleChunk SdsEventHandleChunk;
typedef struct SdsEventHandleRecord SdsEventHandleRecord;
typedef struct SdsFunctionDescriptor SdsFunctionDescriptor;
typedef struct SdsLifetimeMaskBlock SdsLifetimeMaskBlock;
typedef struct SdsMatchResult SdsMatchResult;
typedef struct SdsExpression SdsExpression;
typedef struct SdsSymbol SdsSymbol;
typedef struct SdsReuseEntry SdsReuseEntry;
typedef struct SdsInstructionRule SdsInstructionRule;
typedef struct SdsSourceBinding SdsSourceBinding;
typedef struct SdsSourceBitmapDescriptor SdsSourceBitmapDescriptor;
typedef struct SdsSourceBitmapPayload SdsSourceBitmapPayload;
typedef struct SdsSourceBranchTable SdsSourceBranchTable;
typedef struct SdsSwitchCaseChunk SdsSwitchCaseChunk;
typedef struct SdsSourceFlowBlock SdsSourceFlowBlock;
typedef struct SdsSourceLocationRecord SdsSourceLocationRecord;
typedef struct SdsSourceNeighborChunk SdsSourceNeighborChunk;
typedef struct SdsSourceOwnerIndexChunk SdsSourceOwnerIndexChunk;
typedef struct SdsSourceRelatedRecord SdsSourceRelatedRecord;
typedef struct SdsSourceRewriteUse SdsSourceRewriteUse;
typedef SdsSourceRewriteUse SdsSourceUseRecord;
typedef struct SdsSourceScopeOwner SdsSourceScopeOwner;
typedef struct SdsSourceStatement SdsSourceStatement;
typedef struct SdsSourceVariableAnalysis SdsSourceVariableAnalysis;
typedef struct SdsSpillBookkeeping SdsSpillBookkeeping;
typedef struct SdsTypeDescriptor SdsTypeDescriptor;
typedef struct SdsTypeHeader SdsTypeHeader;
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
typedef struct ccm1q_options_header ccm1q_options_header;
typedef struct tm tm;
typedef struct _EXCEPTION_POINTERS EXCEPTION_POINTERS;

struct _EXCEPTION_RECORD;
struct _iobuf;
struct SdsDerivationEntry;
struct SdsSourceScopeOwner;
struct SdsReuseSnapshot;
struct SdsAction;
struct SdsBitmapChunk;
struct SdsSourceRewriteUse;
struct SdsSourceOwnerIndexChunk;
struct SdsSourceRelatedRecord;
struct SdsSourceNeighborChunk;
struct SdsSwitchCaseChunk;
struct SdsSourceBranchTable;

struct _SCOPETABLE_ENTRY
{
  int EnclosingLevel;
  void *FilterFunc;
  void *HandlerFunc;
};

typedef void *PVOID;

typedef unsigned int DWORD;

typedef struct _SCOPETABLE_ENTRY *PSCOPETABLE_ENTRY;

struct _EH3_EXCEPTION_REGISTRATION
{
  struct _EH3_EXCEPTION_REGISTRATION *Next;
  PVOID ExceptionHandler;
  PSCOPETABLE_ENTRY ScopeTable;
  DWORD TryLevel;
};

typedef struct _EH3_EXCEPTION_REGISTRATION EH3_EXCEPTION_REGISTRATION;

typedef struct _EH3_EXCEPTION_REGISTRATION *PEH3_EXCEPTION_REGISTRATION;

struct CPPEH_RECORD
{
  DWORD old_esp;
  EXCEPTION_POINTERS *exc_ptr;
  struct _EH3_EXCEPTION_REGISTRATION registration;
};

typedef unsigned int UINT;

typedef void *LPVOID;

typedef unsigned int ULONG_PTR;

typedef ULONG_PTR SIZE_T;

typedef char CHAR;

typedef CHAR *LPSTR;

typedef unsigned short WORD;

typedef int BOOL;

typedef unsigned short wchar_t;

typedef wchar_t WCHAR;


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

typedef struct _KEY_EVENT_RECORD KEY_EVENT_RECORD;

typedef short SHORT;

struct _COORD
{
  SHORT X;
  SHORT Y;
};

typedef struct _COORD COORD;

struct _MOUSE_EVENT_RECORD
{
  COORD dwMousePosition;
  DWORD dwButtonState;
  DWORD dwControlKeyState;
  DWORD dwEventFlags;
};

typedef struct _MOUSE_EVENT_RECORD MOUSE_EVENT_RECORD;

struct _WINDOW_BUFFER_SIZE_RECORD
{
  COORD dwSize;
};

typedef struct _WINDOW_BUFFER_SIZE_RECORD WINDOW_BUFFER_SIZE_RECORD;

struct _MENU_EVENT_RECORD
{
  UINT dwCommandId;
};

typedef struct _MENU_EVENT_RECORD MENU_EVENT_RECORD;

struct _FOCUS_EVENT_RECORD
{
  BOOL bSetFocus;
};

typedef struct _FOCUS_EVENT_RECORD FOCUS_EVENT_RECORD;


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

typedef const CHAR *LPCSTR;

typedef unsigned char BYTE;

struct _cpinfo
{
  UINT MaxCharSize;
  BYTE DefaultChar[2];
  BYTE LeadByte[12];
};

typedef BYTE *LPBYTE;

typedef void *HANDLE;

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

typedef DWORD LCID;

typedef WORD *LPWORD;

typedef const void *LPCVOID;

typedef int LONG;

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

struct _SECURITY_ATTRIBUTES
{
  DWORD nLength;
  LPVOID lpSecurityDescriptor;
  BOOL bInheritHandle;
};

typedef struct _SYSTEMTIME SYSTEMTIME;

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

typedef const CHAR *PCNZCH;

typedef WCHAR *LPWSTR;

typedef const WCHAR *PCNZWCH;

typedef const WCHAR *LPCWCH;

typedef struct _EXCEPTION_RECORD EXCEPTION_RECORD;

typedef EXCEPTION_RECORD *PEXCEPTION_RECORD;

struct _EXCEPTION_RECORD
{
  DWORD ExceptionCode;
  DWORD ExceptionFlags;
  struct _EXCEPTION_RECORD *ExceptionRecord;
  PVOID ExceptionAddress;
  DWORD NumberParameters;
  ULONG_PTR ExceptionInformation[15];
};

struct _FILETIME
{
  DWORD dwLowDateTime;
  DWORD dwHighDateTime;
};

typedef struct _FILETIME FILETIME;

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

typedef unsigned short wint_t;

typedef unsigned int size_t;

typedef struct _iobuf FILE;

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

typedef int (*_CoreCrtNonSecureSearchSortCompareFunction)(const void *, const void *);

typedef void (*_crt_signal_t)(int);

typedef int __time32_t;

typedef unsigned int _dev_t;

typedef unsigned short _ino_t;

typedef int _off_t;

#pragma pack(push, 8)
struct _stat32
{
  _dev_t st_dev;
  _ino_t st_ino;
  unsigned short st_mode;
  short st_nlink;
  short st_uid;
  short st_gid;
  _dev_t st_rdev;
  _off_t st_size;
  __time32_t st_atime;
  __time32_t st_mtime;
  __time32_t st_ctime;
};
#pragma pack(pop)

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

struct SdsTypeHeader
{
  unsigned char kind_qualifiers;
  unsigned char derivation_count;
  short derivation_index;
  SdsDerivationEntry *derivation_table;
};

enum SdsDerivationKind {
  SDS_DERIVATION_FUNCTION = 2,
  SDS_DERIVATION_ARRAY = 3,
  SDS_DERIVATION_POINTER = 4,
  SDS_DERIVATION_REFERENCE = 8,
  SDS_DERIVATION_MEMBER_POINTER = 16
};

enum SdsDerivationQualifier {
  SDS_DERIVATION_CONST = 1,
  SDS_DERIVATION_VOLATILE = 2,
};

struct SdsDerivationEntry
{
  int kind_or_flags;
  union {
    unsigned int polymorphic_payload;
    unsigned int array_bound;
    SdsFunctionDescriptor *function_descriptor;
    SdsSymbol *symbol_record;
    SdsTypeDescriptor *type_record;
  };
};

int set_derivation(SdsTypeHeader *header, int entry, int kind, int payload);
int set_derivation_at(SdsTypeHeader *header, int entry, int kind, int payload);
void copy_type_derivations(SdsTypeHeader *source, SdsTypeHeader *destination, int extra_entries);

struct SdsExpression
{
  SdsTypeHeader type_header;
  unsigned short flags;
  unsigned char opcode;
  unsigned char opcode_padding;
  /* The source optimizer attaches usage and evaluation state to the tree. */
  SdsSourceScopeOwner *source_owner;
  SdsExpression *effects_before_value;
  SdsSourceUseRecord *source_use;
  struct SdsSubexpressionOccurrence *subexpression_occurrence;
  /* The opcode selects the operands and any additional state. */
  union {
    struct {
      union {
        SdsExpression *left_operand;
        SdsSymbol *symbol;
        SdsSourceVariableAnalysis *source_variable;
        unsigned int register_id;
        unsigned int condition_code;
      };
      union {
        SdsExpression *right_operand;
        unsigned int symbol_addend;
      };
    };
    struct {
      unsigned int constant_word;
      unsigned int constant_high_word;
    };
    unsigned int constant_words[2];
  };
  union {
    unsigned int comparison_options;
    unsigned int logical_not_options;
    unsigned int parenthesized;
    unsigned int argument_stack_bytes;
    SdsExpression *third_operand;
  };
  union {
    SdsSourceVariableAnalysis *loaded_variable;
    SdsSpillBookkeeping *spill_record;
  };
  unsigned int saved_type_class;
};

_Static_assert(sizeof(SdsTypeHeader) == 8 &&
               __builtin_offsetof(SdsExpression, opcode) == 10 &&
               __builtin_offsetof(SdsExpression, source_owner) == 12 &&
               __builtin_offsetof(SdsExpression, effects_before_value) == 16 &&
               __builtin_offsetof(SdsExpression, source_use) == 20 &&
               __builtin_offsetof(SdsExpression, left_operand) == 28 &&
               __builtin_offsetof(SdsExpression, right_operand) == 32 &&
               __builtin_offsetof(SdsExpression, constant_word) == 28 &&
               __builtin_offsetof(SdsExpression, constant_high_word) == 32 &&
               __builtin_offsetof(SdsExpression, third_operand) == 36 &&
               sizeof(SdsExpression) == 48, "expression operand layout");

struct SdsInstructionRule
{
  unsigned int type_class_mask;
  unsigned char size_set;
  unsigned char node_opcode;
  unsigned char opcode_dependent_aux;
  unsigned char temporary_selector_or_busy_preserve;
  struct SdsInstructionRule **left_rule_list;
  struct SdsInstructionRule **right_rule_list;
  const char *template_pointer;
  unsigned int rule_extension;
};

typedef struct SdsMatchScore
{
  short affinity;
  short destructive;
} SdsMatchScore;

struct SdsMatchResult
{
  char *expansion;
  unsigned int expansion_storage;
  unsigned int register_mask;
  SdsTypeHeader matched_type;
  SdsExpression *deferred_node;
  SdsInstructionRule *deferred_rule;
  SdsMatchScore score;
};

_Static_assert(sizeof(SdsMatchScore) == 4 &&
               __builtin_offsetof(SdsMatchScore, destructive) == 2 &&
               __builtin_offsetof(SdsMatchResult, expansion) == 0 &&
               __builtin_offsetof(SdsMatchResult, register_mask) == 8 &&
               __builtin_offsetof(SdsMatchResult, matched_type) == 12 &&
               __builtin_offsetof(SdsMatchResult, deferred_node) == 20 &&
               __builtin_offsetof(SdsMatchResult, deferred_rule) == 24 &&
               __builtin_offsetof(SdsMatchResult, score) == 28 &&
               sizeof(SdsMatchResult) == 32, "deferred operand match layout");

struct SdsReuseEntry
{
  struct SdsReuseEntry *next;
  struct SdsReuseEntry *previous;
  short register_id;
  signed char memory_class;
  unsigned char memory_class_padding;
  SdsExpression *expression;
  unsigned int dependency_mask;
};

struct SdsSourceBinding
{
  struct SdsSourceBinding *next_in_cost_order;
  struct SdsSourceBinding *next_in_owner_list_candidate;
  struct SdsSourceBinding *group_member_chain;
  struct SdsSourceBinding *alias_next_candidate;
  struct SdsSourceBinding *pending_next;
  struct SdsSourceBinding *previous_in_cost_order;
  SdsSourceScopeOwner *scope_or_alias_owner_candidate;
  SdsBitmapChunk *related_record_bitmap;
  struct SdsSourceBinding *redirect_binding;
  unsigned int ordinal_index;
  unsigned int unsigned_cost_tie;
  SdsBitmapChunk *statement_index_bitmap;
  unsigned char binding_flags;
  signed char cost_kind;
  unsigned char cost_kind_padding[2];
  struct SdsSourceBinding *cost_parent_chain;
  int occurrence_count;
  int weighted_occurrence_count;
  int occurrence_scale;
  int weighted_occurrence_scale;
  int weighted_score;
  int estimated_benefit;
  int ranking_benefit;
  unsigned int grouping_key;
  unsigned int location_value;
  unsigned char location_class;
};

enum SdsOwnerFlags {
  SDS_OWNER_ARGUMENT = 1,
  SDS_OWNER_MORTAL = 2,
  SDS_OWNER_VARIANT = 4,
  SDS_OWNER_SUBALLOCATED = 8,
  SDS_OWNER_ADDRESS_EXPRESSION = 16,
  SDS_OWNER_AUTO_ADDRESS = 32
};

struct SdsSourceScopeOwner
{
  struct SdsSourceScopeOwner *next_in_source_owner_list;
  unsigned int owner_link_storage;
  struct SdsSourceScopeOwner *next_in_identity_bucket;
  SdsExpression *promotion_expression;
  unsigned int expression_identity;
  unsigned char owner_flags;
  unsigned char binding_flags_padding[3];
  unsigned int location_event_index;
  unsigned int ordinal;
  unsigned int membership_index;
  void *source_analysis_or_payload;
  unsigned int memory_alias_class;
  int selected_register;
  signed char source_cost_kind;
  unsigned char source_cost_padding[3];
  struct SdsSourceScopeOwner *parent_cost_owner;
  int first_cost_scale;
  int second_cost_scale;
  unsigned int reserved_owner_state;
  unsigned int argument_frame_offset;
  unsigned int grouping_key;
  unsigned int reserved_owner_index;
  struct SdsSourceRelatedRecord *related_records;
  SdsBitmapChunk *related_record_mask;
  struct SdsSourceBinding *first_binding;
  struct SdsSourceBinding *second_binding;
  unsigned int reserved_binding_state;
};

_Static_assert(sizeof(SdsSourceScopeOwner) == 100 &&
               __builtin_offsetof(SdsSourceScopeOwner, selected_register) == 44,
               "source expression owner layout");

struct SdsBitmapChunk
{
  struct SdsBitmapChunk *next;
  unsigned int word_count;
  unsigned int words[];
};

struct SdsSourceRelatedRecord
{
  struct SdsSourceRelatedRecord *next;
  unsigned int record_index;
  SdsSourceScopeOwner *owner;
  SdsSourceFlowBlock *definition_block;
  SdsSourceStatement *definition_statement;
  signed char is_free;
  unsigned char free_flag_padding[3];
};

_Static_assert(__builtin_offsetof(SdsSourceRelatedRecord, definition_block) == 0x0c &&
               __builtin_offsetof(SdsSourceRelatedRecord, definition_statement) == 0x10 &&
               __builtin_offsetof(SdsSourceRelatedRecord, is_free) == 0x14 &&
               sizeof(SdsSourceRelatedRecord) == 0x18, "related definition record layout");

struct SdsLifetimeMaskBlock
{
  struct SdsLifetimeMaskBlock *next;
  unsigned short slot_count;
  unsigned char event_metadata[114];
  int first_slot_stack_offset;
  unsigned int first_slot_mask;
  int second_slot_stack_offset;
};

struct SdsSourceVariableAnalysis
{
  union {
    void *location_records;
    SdsSourceLocationRecord *object_pieces;
  };
  unsigned int storage_value;
  unsigned int flags;
  union {
    unsigned char location_payload[8];
    struct {
      unsigned int generated_label;
      unsigned char assembly_symbol_storage[4];
    } assembly_symbol;
  };
  signed char storage_class;
  unsigned char storage_class_padding[3];
  SdsTypeHeader type_header;
  unsigned char parameter_metadata[8];
  int parameter_offset;
  SdsSourceBitmapDescriptor *lifetime_descriptor;
  char name[1];
};

_Static_assert(__builtin_offsetof(SdsSourceVariableAnalysis,
                                  assembly_symbol.generated_label) == 0x0c &&
               __builtin_offsetof(SdsSourceVariableAnalysis,
                                  storage_class) == 0x14 &&
               __builtin_offsetof(SdsSourceVariableAnalysis,
                                  name) == 0x30,
               "source analysis assembly-symbol variant layout");
_Static_assert(__builtin_offsetof(SdsSourceVariableAnalysis,
                                  lifetime_descriptor) == 0x2c,
               "source analysis lifetime descriptor offset");

struct SdsTypeDescriptor
{
  SdsSymbol *first_member;
  unsigned int size;
  unsigned char tag_flags;
  unsigned char class_flags;
  unsigned char tag_attribute_storage;
  unsigned char pointer_storage_flags;
  unsigned int generated_label;
  unsigned short lookup_scope;
  unsigned short linkage_slot;
  signed char record_class;
  signed char declared_linkage;
  unsigned char linkage_storage[2];
  SdsTypeHeader alias_type;
};

enum SdsTypeDescriptorClassFlags {
  SDS_TYPE_CLASS_ABSTRACT = 0x80
};

_Static_assert(__builtin_offsetof(SdsTypeDescriptor, class_flags) == 0x09 &&
               __builtin_offsetof(SdsTypeDescriptor, alias_type) == 0x18,
               "type descriptor class flag layout");

struct SdsSymbol
{
  struct SdsSymbol *next;
  union {
    unsigned int payload;
    unsigned int source_debug_mode;
    int signed_payload;
    unsigned short vtable_slot;
    struct {
      unsigned char formal_parameter_flags;
      unsigned char payload_middle_byte;
      unsigned char member_function_flags;
      unsigned char parameter_flags;
    };
  };
  unsigned int flags;
  unsigned int generated_label;
  unsigned short lookup_scope;
  /* Selected by record kind and the phase that owns this record. */
  union {
    unsigned short default_argument_slot;
    unsigned short constructor_initializer_slot;
    unsigned short saved_token_position;
    unsigned short label_source_position;
    unsigned short virtual_cast_group;
    unsigned short virtual_method_index;
    unsigned short anonymous_union_path;
  };
  signed char record_class;
  signed char declared_linkage;
  unsigned char linkage_storage[2];
  SdsTypeHeader type_header;
  union {
    struct SdsSymbol *hash_next;
    struct SdsSymbol *name_list_next;
  };
  unsigned char nominal_linkage_data[8];
  unsigned int declaration_block_scope;
  char name[1];
};

enum SdsNominalParameterFlags {
  SDS_NOMINAL_UNCHECKED_PARAMETERS = 0x80
};

_Static_assert(__builtin_offsetof(SdsSymbol, type_header) == 24 &&
               __builtin_offsetof(SdsSymbol, lookup_scope) == 16 &&
               __builtin_offsetof(SdsSymbol, name) == 48 &&
               sizeof(SdsSymbol) == 52, "short and named symbol allocation sizes");

_Static_assert(__builtin_offsetof(SdsSymbol, payload) == 0x04 &&
               __builtin_offsetof(SdsSymbol, member_function_flags) == 0x06 &&
               __builtin_offsetof(SdsSymbol, parameter_flags) == 0x07 &&
               __builtin_offsetof(SdsSymbol, flags) == 0x08,
               "nominal record parameter flag layout");

struct SdsCostPair
{
  int first;
  int second;
};

struct SdsBasicBlock
{
  struct SdsBasicBlock *next;
  unsigned int flags;
  unsigned int incoming_branches;
  unsigned int emission_label;
  SdsAction *first_action;
  SdsAction *last_action;
  unsigned char block_metadata[4];
  void *source_context;
  SdsReuseSnapshot *cache_snapshot;
  unsigned char branch_kind;
  unsigned char branch_kind_padding[3];
  struct SdsBasicBlock *target_block;
};

_Static_assert(__builtin_offsetof(SdsBasicBlock, last_action) == 0x14 &&
               __builtin_offsetof(SdsBasicBlock, source_context) == 0x1c &&
               sizeof(SdsBasicBlock) == 0x2c,
               "compiler block action tail and record size");

struct SdsAction
{
  struct SdsAction *next;
  struct SdsAction *previous;
  unsigned int inherited_action_word;
  SdsSourceStatement *source_statement;
  unsigned int emission_label;
  unsigned char flags;
  unsigned char kind;
  unsigned char kind_padding[2];
  /* The action kind selects the active member in each union. */
  union {
    unsigned int payload;
    SdsExpression *expression;
    SdsSymbol *source_label;
    SdsSourceLocationRecord *source_location;
    SdsSourceVariableAnalysis *parameter;
    SdsAsmTextRecord *first_asm_text_record;
    char *listing_source_path;
    struct {
      unsigned char home_kind;
      unsigned char home_kind_padding[3];
    };
  };
  union {
    SdsAsmTextRecord *last_asm_text_record;
    unsigned int home_register;
    unsigned int home_stack_offset;
    unsigned int string_alignment;
    unsigned int integer_value;
    unsigned int first_float_word;
    unsigned int padding_bytes;
    unsigned int address_size;
    unsigned int label_alignment;
    unsigned int space_export_word;
    struct {
      unsigned char export_symbol;
      unsigned char export_symbol_padding[3];
    };
  };
  union {
    unsigned int sequence_or_payload;
    char *home_name;
    char *data_label_name;
  };
  union {
    char *data_text;
    unsigned int float_size;
    unsigned int space_size;
  };
  char *data_space_name;
};

_Static_assert(__builtin_offsetof(SdsSymbol, default_argument_slot) == 0x12,
               "nominal record slot");
_Static_assert(__builtin_offsetof(SdsSymbol, declared_linkage) == 0x15,
               "nominal record linkage");
_Static_assert(__builtin_offsetof(SdsAction, expression) == 0x18 &&
               __builtin_offsetof(SdsAction, export_symbol) == 0x1c,
               "action expression and export flag layout");
_Static_assert(__builtin_offsetof(SdsAction, first_float_word) == 0x1c &&
               __builtin_offsetof(SdsAction, sequence_or_payload) == 0x20 &&
               __builtin_offsetof(SdsAction, data_text) == 0x24 &&
               sizeof(SdsAction) == 0x2c, "compiler action payload layout");

enum SdsCompilerActionFlags {
  SDS_ACTION_DEBUG_SYMBOL = 0x01,
  SDS_ACTION_FOLD = 0x02,
  SDS_ACTION_SPLIT = 0x04
};

struct SdsReuseSnapshot
{
  SdsReuseEntry *head;
  int references;
};

struct SdsEventHandleRecord
{
  unsigned int diagnostic_position;
  unsigned char event_prefix_storage[4];
  struct SdsEventHandleRecord *predecessor;
  struct SdsBasicBlock *owner;
  SdsAction **action_boundary;
  unsigned int event_context_storage;
  unsigned int scope_event_index;
  struct SdsSourceRewriteUse *first_rewrite_use;
};

struct SdsSourceRewriteUse
{
  struct SdsSourceRewriteUse *next;
  void *context_handle;
  unsigned int phase_data;
  unsigned int alias_class;
  void *owner_identity;
  SdsSourceBinding *variant_binding;
  SdsSourceBinding *invariant_binding;
  struct SdsSourceOwnerIndexChunk *record_indices;
  unsigned char use_count;
  unsigned char definition_count;
  unsigned char use_then_definition_count;
  unsigned char definition_then_use_count;
  unsigned char multiplicity;
  signed char alias_use_count;
  unsigned char alias_definition_count;
  signed char implicit_alias_definition_count;
};

enum { SDS_DEFINITION_INDICES_PER_CHUNK = 6 };

struct SdsSourceOwnerIndexChunk
{
  struct SdsSourceOwnerIndexChunk *next;
  int count;
  unsigned int indices[SDS_DEFINITION_INDICES_PER_CHUNK];
};

_Static_assert(__builtin_offsetof(SdsSourceOwnerIndexChunk, indices) == 8 &&
               sizeof(SdsSourceOwnerIndexChunk) == 32, "definition index chunk layout");

enum { SDS_EVENT_HANDLES_PER_CHUNK = 62 };

struct SdsEventHandleChunk
{
  struct SdsEventHandleChunk *next;
  unsigned short count;
  unsigned short count_padding;
  void *entries[SDS_EVENT_HANDLES_PER_CHUNK];
};

typedef struct SdsEventHandleTable {
  SdsEventHandleChunk *head;
  SdsEventHandleChunk *tail;
} SdsEventHandleTable;

void reset_event_handles(SdsEventHandleTable *table);

#ifndef CCM1Q_DATA_SECTION
extern SdsEventHandleTable definition_handle_table;
extern SdsEventHandleTable action_handle_chunks;
extern SdsEventHandleTable object_handle_chunks;
extern SdsEventHandleTable block_handle_chunks;
extern SdsEventHandleTable lifetime_handle_chunks;
extern SdsEventHandleTable variable_handle_chunks;
#endif

SdsEventHandleChunk **allocate_index_chunk(SdsEventHandleChunk **allocation);
SdsEventHandleChunk *append_index_entry(SdsEventHandleTable *table, void *entry);
SdsEventHandleRecord *get_handle(const SdsEventHandleTable *table, unsigned int event_index);


_Static_assert(__builtin_offsetof(SdsEventHandleChunk, entries) == 8 &&
               sizeof(SdsEventHandleChunk) == 256, "indexed record chunk layout");


struct SdsSourceStatement
{
  unsigned int diagnostic_position;
  struct SdsSourceStatement *next;
  struct SdsSourceStatement *previous;
  SdsSourceFlowBlock *owner_block;
  void *action_or_context;
  unsigned int statement_context_storage;
  unsigned int statement_index;
  SdsSourceUseRecord *first_use;
  SdsBitmapChunk *reaching_definitions_in;
  SdsBitmapChunk *reaching_definitions_out;
  SdsBitmapChunk *generated_definitions;
  SdsBitmapChunk *killed_definitions;
  SdsBitmapChunk *live_in;
  SdsBitmapChunk *live_out;
  SdsBitmapChunk *live_gen;
  SdsBitmapChunk *live_kill;
};

typedef struct SdsDeferredBranchLabel {
  struct SdsDeferredBranchLabel *next;
  SdsSymbol *symbol;
} SdsDeferredBranchLabel;

struct SdsSourceFlowBlock
{
  struct SdsSourceFlowBlock *next;
  unsigned int flags;
  unsigned int incoming_branches;
  unsigned int emission_label;
  SdsAction *first_action;
  SdsAction *last_action;
  SdsSourceStatement *first_statement;
  SdsSourceStatement *statement_tail;
  unsigned int branch_context_storage;
  unsigned char branch_kind;
  unsigned char branch_kind_padding[3];
  struct SdsSourceFlowBlock *branch_target;
  struct SdsDeferredBranchLabel *deferred_branch_labels;
  SdsExpression *branch_expression;
  SdsSourceBranchTable *case_table;
  unsigned int block_number;
  unsigned int dominator_index;
  struct SdsSourceFlowBlock *next_in_flow_order;
  struct SdsSourceFlowBlock *next_in_reverse_flow_order;
  unsigned int depth_first_order;
  struct SdsSourceFlowBlock *immediate_dominator;
  struct SdsSourceFlowBlock *first_dominator_child;
  struct SdsSourceFlowBlock *next_dominator_sibling;
  int dominator_depth;
  SdsBitmapChunk *dominators;
  SdsSourceNeighborChunk *neighbor_chunks;
  SdsBitmapChunk *reaching_definitions_in;
  SdsBitmapChunk *reaching_definitions_out;
  SdsBitmapChunk *generated_definitions;
  SdsBitmapChunk *killed_definitions;
  SdsBitmapChunk *live_in;
  SdsBitmapChunk *live_out;
  SdsBitmapChunk *live_gen;
  SdsBitmapChunk *live_kill;
  struct SdsSourceFlowBlock *worklist_next;
  struct SdsLoopRecord *innermost_loop;
  unsigned int weight_or_dominator_rank;
};

_Static_assert(__builtin_offsetof(SdsSourceFlowBlock, branch_expression) == 48
               && __builtin_offsetof(SdsSourceFlowBlock, case_table) == 52
               && sizeof(SdsSourceFlowBlock) == 144,
               "flow block branch fields");

struct SdsSourceBranchTable
{
  SdsSymbol *selector_symbol;
  SdsSwitchCaseChunk *targets;
  SdsSwitchCaseChunk *last_target_chunk;
  unsigned int minimum;
  unsigned int maximum;
  unsigned int case_count;
  int signed_minimum;
  int signed_maximum;
  unsigned int combined_case_bits;
  unsigned int reserved_case_word;
  unsigned char case_alignment;
  unsigned char case_alignment_padding[3];
  SdsSwitchCaseChunk *sorted_targets;
  SdsSwitchCaseChunk *sorted_tail;
  unsigned int sorted_minimum;
  unsigned int sorted_maximum;
  unsigned int sorted_case_count;
  int sorted_signed_minimum;
  int sorted_signed_maximum;
  unsigned int sorted_case_bits;
  unsigned int sorted_delta_bits;
  unsigned char sorted_case_alignment;
  unsigned char sorted_delta_alignment;
  unsigned char switch_alignment_padding[2];
  unsigned char mode;
  signed char forced_strategy;
  signed char selector_width;
  signed char case_width;
};

enum { SDS_NEIGHBORS_PER_CHUNK = 5 };

struct SdsSourceNeighborChunk
{
  struct SdsSourceNeighborChunk *next;
  unsigned short count;
  unsigned short count_padding;
  SdsSourceFlowBlock *neighbors[SDS_NEIGHBORS_PER_CHUNK];
};

_Static_assert(sizeof(SdsSourceNeighborChunk) == 28
               && __builtin_offsetof(SdsSourceNeighborChunk, neighbors) == 8,
               "flow neighbor chunk layout");

typedef struct SdsSwitchCase
{
  int value;
  union {
    int target;
    SdsSourceFlowBlock *target_block;
  };
} SdsSwitchCase;

struct SdsSwitchCaseChunk
{
  SdsSwitchCaseChunk *next;
  unsigned int count;
  SdsSwitchCase entries[];
};

enum { SDS_SWITCH_CASES_PER_CHUNK = 15 };

_Static_assert(sizeof(SdsSwitchCase) == 8
               && __builtin_offsetof(SdsSwitchCaseChunk, entries) == 8,
               "switch case chunk layout");
_Static_assert(__builtin_offsetof(SdsSourceBranchTable, sorted_targets) == 44
               && __builtin_offsetof(SdsSourceBranchTable, mode) == 84
               && sizeof(SdsSourceBranchTable) == 88, "switch table layout");

struct SdsSpillBookkeeping
{
  struct SdsSpillBookkeeping *next;
  struct SdsSpillBookkeeping *previous;
  int position_before;
  int position_after;
  int stack_offset;
  int stack_delta;
};

enum SdsFunctionDescriptorFlags {
  SDS_FUNCTION_HAS_PROTOTYPE = 1u,
  SDS_FUNCTION_CALLEE_POPS_ARGUMENTS = 2u,
  SDS_FUNCTION_UNCHECKED_PARAMETERS = 0x80000000u,
  SDS_FUNCTION_PARAMETER_BYTES_SHIFT = 2,
  SDS_FUNCTION_PARAMETER_BYTES_MASK = 0x1fffcu
};

struct SdsFunctionDescriptor
{
  SdsSymbol *formal_records;
  unsigned int flags_and_parameter_count;
  unsigned int declaration_flags;
  unsigned int generated_label;
  unsigned short parameter_scope_id;
};

struct SdsSourceLocationRecord
{
  struct SdsSourceLocationRecord *next;
  unsigned int packed_location;
  unsigned int flags;
  unsigned int source_label;
  unsigned char location_metadata[4];
  signed char record_class;
  unsigned char event_metadata[23];
  unsigned int event_position;
};

_Static_assert(__builtin_offsetof(SdsSourceLocationRecord, record_class) == 20
               && __builtin_offsetof(SdsSourceLocationRecord, event_position) == 44,
               "location record layout");

struct SdsSourceBitmapDescriptor
{
  unsigned char descriptor_prefix[16];
  SdsBitmapChunk *bitmap;
  unsigned int context_count;
};

_Static_assert(__builtin_offsetof(SdsSourceBitmapDescriptor, bitmap) == 0x10 &&
               __builtin_offsetof(SdsSourceBitmapDescriptor, context_count) == 0x14,
               "source bitmap descriptor layout");

struct SdsSourceBitmapPayload
{
  unsigned char record_prefix[8];
  unsigned char source_flags_low;
  unsigned char lifetime_metadata[35];
  SdsSourceBitmapDescriptor *lifetime_descriptor;
};

typedef SdsSourceNeighborChunk SdsSourceSuccessorChunk;

#include "ccm1q_types.h"

#endif
