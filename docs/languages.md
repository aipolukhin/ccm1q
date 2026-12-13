# C and C++ language support

Use byte `0x50` of the options header to choose the source dialect.
[Options file and invocation](guide.md).

| Mode | Language baseline |
| --- | --- |
| C (`0`) | ANSI X3.159-1989 and ISO/IEC 9899:1990, commonly called C89 and C90. The dialect has extensions and differences described below. |
| C++ (`1`) | Pre-ISO C++ based on *The Annotated C++ Reference Manual*, predating C++98. Use the feature table below to check compatibility with your source. |

## C89 and C90

The compiler emits assembly for prototypes, old-style function definitions,
enumerations, structures and unions, bit fields, structure returns, function
pointers, variadic calls, integer conversions, and `const` and `volatile`
qualification. The documented examples compile with both two-byte and
four-byte target `int`. [C examples](../tests/fixtures/compiler/dialects).

The default profile accepts `//` comments and the `asm` extension in C
mode. With file-scope objects, use an `extern` declaration and one actual
definition. The example with repeated tentative definitions followed by an
initialized definition is diagnosed as a redefinition. [Tentative definition example](../tests/fixtures/compiler/dialects/c12_tentative_definitions.i).

C99 constructs that produce diagnostics in the supplied cases include
designated initializers, declarations after a statement in a block,
declarations in `for` initializers, variable-length arrays, and `long long`.
[C99 diagnostic examples](../tests/fixtures/compiler/dialects).

## Pre-ISO C++

| Feature | Observed compiler result |
| --- | --- |
| Classes, construction, copies, destruction, and temporary lifetimes | Emits assembly for the supplied cases. |
| Overloads, references, default arguments, overloaded operators, and static members | Emits assembly for the supplied cases. |
| Virtual calls and destructors, multiple inheritance, and conversion to a virtual base | Emits assembly for the supplied cases. |
| Array `new` and `delete`, member pointers, and C language linkage | Emits assembly for the supplied cases. |
| Class and function templates and `try`, `throw`, and `catch` | Produces a diagnostic. |
| Namespaces, `using`, `dynamic_cast`, `typeid`, `static_cast`, built-in `bool` and `wchar_t`, and `explicit` | Produces a diagnostic in the corresponding example. |

[C++ examples](../tests/fixtures/compiler/dialects).

Member-pointer representation depends on the class's inheritance model.
For the tested single, multiple, and virtual-inheritance cases, the target
sizes are as follows. [Member-pointer example](../tests/fixtures/compiler/dialects/cxx20_member_pointer_widths.i).

| Inheritance | Pointer to a data member | Pointer to a member function |
| --- | ---: | ---: |
| Single | 4 bytes | 4 bytes |
| Multiple | 4 bytes | 8 bytes |
| Virtual bases | 8 bytes | 12 bytes |

Keep member-pointer declarations and type layouts consistent across
translation units. Use `extern "C"` on declarations that must share C
symbol names with other translation units. [C linkage example](../tests/fixtures/compiler/dialects/cxx21_c_language_linkage.i).

## Qualification scope

The feature tables describe observed parsing, diagnostics, and assembly
generation. The smoke suite runs all 45 configurations.
The preprocessor, assembler, linker, target libraries, and target execution
require their own checks. [Compiler verification](../README.md#verify).

## Dialect matrix

The matrix uses `tests/fixtures/compiler/standard.bin` with the dialect
byte at `0x50` and the target `int` size in bytes at `0x44`. Each cell lists
the exit code and observed output. Assembly cases wrote `compiler.s` with
empty stdout and stderr. Diagnostic cases wrote to stderr and produced no
assembly or stdout.

| C fixture (`0x50 = 0`) | 2-byte `int` | 4-byte `int` |
| --- | --- | --- |
| [c01_prototype_and_old_style](../tests/fixtures/compiler/dialects/c01_prototype_and_old_style.i) | 0 · assembly | 0 · assembly |
| [c02_aggregate_bit_fields](../tests/fixtures/compiler/dialects/c02_aggregate_bit_fields.i) | 0 · assembly | 0 · assembly |
| [c03_struct_return_and_callback](../tests/fixtures/compiler/dialects/c03_struct_return_and_callback.i) | 0 · assembly | 0 · assembly |
| [c04_varargs_and_promotions](../tests/fixtures/compiler/dialects/c04_varargs_and_promotions.i) | 0 · assembly | 0 · assembly |
| [c05_integer_data_model](../tests/fixtures/compiler/dialects/c05_integer_data_model.i) | 0 · assembly | 0 · assembly |
| [c06_volatile_and_const](../tests/fixtures/compiler/dialects/c06_volatile_and_const.i) | 0 · assembly | 0 · assembly |
| [c07_designated_initializers](../tests/fixtures/compiler/dialects/c07_designated_initializers.i) | 1 · diagnostic | 1 · diagnostic |
| [c08_mixed_declarations](../tests/fixtures/compiler/dialects/c08_mixed_declarations.i) | 1 · diagnostic | 1 · diagnostic |
| [c09_for_scope_declaration](../tests/fixtures/compiler/dialects/c09_for_scope_declaration.i) | 1 · diagnostic | 1 · diagnostic |
| [c10_variable_length_array](../tests/fixtures/compiler/dialects/c10_variable_length_array.i) | 1 · diagnostic | 1 · diagnostic |
| [c11_long_long](../tests/fixtures/compiler/dialects/c11_long_long.i) | 1 · diagnostic | 1 · diagnostic |
| [c12_tentative_definitions](../tests/fixtures/compiler/dialects/c12_tentative_definitions.i) | 1 · diagnostic | 1 · diagnostic |

| C++ fixture (`0x50 = 1`) | 4-byte `int` |
| --- | --- |
| [cxx01_lifetime_and_copy](../tests/fixtures/compiler/dialects/cxx01_lifetime_and_copy.i) | 0 · assembly |
| [cxx02_overload_defaults_and_reference](../tests/fixtures/compiler/dialects/cxx02_overload_defaults_and_reference.i) | 0 · assembly |
| [cxx03_virtual_dispatch_and_destructor](../tests/fixtures/compiler/dialects/cxx03_virtual_dispatch_and_destructor.i) | 0 · assembly |
| [cxx04_multiple_inheritance](../tests/fixtures/compiler/dialects/cxx04_multiple_inheritance.i) | 0 · assembly |
| [cxx05_virtual_base_conversion](../tests/fixtures/compiler/dialects/cxx05_virtual_base_conversion.i) | 0 · assembly |
| [cxx06_operator_overload_and_static_member](../tests/fixtures/compiler/dialects/cxx06_operator_overload_and_static_member.i) | 0 · assembly |
| [cxx07_array_new_delete](../tests/fixtures/compiler/dialects/cxx07_array_new_delete.i) | 0 · assembly |
| [cxx08_member_pointer](../tests/fixtures/compiler/dialects/cxx08_member_pointer.i) | 0 · assembly |
| [cxx09_class_template](../tests/fixtures/compiler/dialects/cxx09_class_template.i) | 1 · diagnostic |
| [cxx10_function_template](../tests/fixtures/compiler/dialects/cxx10_function_template.i) | 1 · diagnostic |
| [cxx11_exceptions](../tests/fixtures/compiler/dialects/cxx11_exceptions.i) | 1 · diagnostic |
| [cxx12_namespace](../tests/fixtures/compiler/dialects/cxx12_namespace.i) | 1 · diagnostic |
| [cxx13_dynamic_cast](../tests/fixtures/compiler/dialects/cxx13_dynamic_cast.i) | 1 · diagnostic |
| [cxx14_typeid](../tests/fixtures/compiler/dialects/cxx14_typeid.i) | 1 · diagnostic |
| [cxx15_named_casts](../tests/fixtures/compiler/dialects/cxx15_named_casts.i) | 1 · diagnostic |
| [cxx16_bool](../tests/fixtures/compiler/dialects/cxx16_bool.i) | 1 · diagnostic |
| [cxx17_builtin_wchar_t](../tests/fixtures/compiler/dialects/cxx17_builtin_wchar_t.i) | 1 · diagnostic |
| [cxx18_temporary_lifetime](../tests/fixtures/compiler/dialects/cxx18_temporary_lifetime.i) | 0 · assembly |
| [cxx19_explicit_constructor](../tests/fixtures/compiler/dialects/cxx19_explicit_constructor.i) | 1 · diagnostic |
| [cxx20_member_pointer_widths](../tests/fixtures/compiler/dialects/cxx20_member_pointer_widths.i) | 0 · assembly |
| [cxx21_c_language_linkage](../tests/fixtures/compiler/dialects/cxx21_c_language_linkage.i) | 0 · assembly |
