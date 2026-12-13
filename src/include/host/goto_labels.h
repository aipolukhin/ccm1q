#ifndef CCM1Q_GOTO_LABELS_H
#define CCM1Q_GOTO_LABELS_H

#include "../compiler_records.h"

enum SdsGotoLabelState {
    SDS_GOTO_LABEL_DEFINED = 1,
    SDS_GOTO_LABEL_UNRESOLVED = 2,
};

typedef struct SdsPendingGoto {
    struct SdsPendingGoto *next;
    SdsSourceFlowBlock *source;
    int scope_mark;
} SdsPendingGoto;

typedef struct SdsGotoLabel {
    struct SdsGotoLabel *next;
    const char *name;
    unsigned char state;
    union {
        SdsPendingGoto *pending;
        SdsSourceFlowBlock *target;
    };
} SdsGotoLabel;

_Static_assert(__builtin_offsetof(SdsGotoLabel, state) == 8
               && __builtin_offsetof(SdsGotoLabel, pending) == 12
               && sizeof(SdsGotoLabel) == 16 && sizeof(SdsPendingGoto) == 12,
               "source goto label and pending branch records");

extern SdsGotoLabel *label_list;

SdsGotoLabel *allocate_label_record(void);
SdsPendingGoto *allocate_pending_goto(void);
SdsGotoLabel *find_label_record(const char *name);
void define_label_here(SdsGotoLabel *label, int statement_flags);

int cxx_resolve_goto_scope_mark(const SdsGotoLabel *label, const SdsPendingGoto *pending, int statement_flags);
void cxx_note_defined_goto(const SdsGotoLabel *label, unsigned int statement_flags);

#endif
