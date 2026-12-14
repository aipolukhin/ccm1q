#ifndef CCM1Q_FUNCTION_CODEGEN_H
#define CCM1Q_FUNCTION_CODEGEN_H

#include "../compiler_records.h"

enum SdsFramePointerMode {
  SDS_FRAME_UNDECIDED,
  SDS_FRAME_STACK_BYTE_DISPLACEMENT,
  SDS_FRAME_STACK_WORD_DISPLACEMENT,
  SDS_FRAME_POINTER_REQUIRED
};

/* Synthesized definitions use a generated label and an existing function symbol. */
enum { SDS_SYNTHESIZED_FUNCTION = 66 };

extern unsigned char frame_pointer_mode;
extern SdsExpression *return_location;
extern SdsTypeHeader return_type;
extern SdsInstructionRule *return_rule;
extern int return_in_memory;
extern char returns_void;
extern char returns_plain_int;

char compile_function_definition(SdsTypeHeader *declarator_type, int storage_class,
                                 int (*parse_body)(int flags));

#endif
