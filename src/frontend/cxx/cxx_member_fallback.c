/* Synthesize a destructor call for a resolved destructor name
 * without a matching member. Then consume the empty argument list. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *, SdsTypeHeader *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *, SdsExpression *, char, int, unsigned int *);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern int __cdecl expect_token(int);
SdsExpression *__cdecl cxx_member_fallback(SdsExpression *object);

SdsExpression *__cdecl cxx_member_fallback(SdsExpression *object)
{
    SdsTypeHeader object_type;
    ccm_header_base_step(&object->type_header, &object_type);
    SdsSymbol *class_record = (SdsSymbol *)struct_descriptor(&object_type);
    SdsExpression *destructor = cxx_synthesize_destructor(class_record, object, 2, 0, 0);
    if (!destructor)
        destructor = make_int_constant(0);
    expect_token(TOKEN_LEFT_PAREN);
    expect_token(TOKEN_RIGHT_PAREN);
    return destructor;
}
