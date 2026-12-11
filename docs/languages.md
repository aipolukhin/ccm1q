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
four-byte target `int`. [C examples](../tools/audit/dialects).

The default profile accepts `//` comments and the `asm` extension in C
mode. With file-scope objects, use an `extern` declaration and one actual
definition. The example with repeated tentative definitions followed by an
initialized definition is diagnosed as a redefinition. [Tentative definition example](../tools/audit/dialects/c12_tentative_definitions.i).

C99 constructs that produce diagnostics in the supplied cases include
designated initializers, declarations after a statement in a block,
declarations in `for` initializers, variable-length arrays, and `long long`.
[C99 diagnostic examples](../tools/audit/dialects).

## Pre-ISO C++

| Feature | Observed compiler result |
| --- | --- |
| Classes, construction, copies, destruction, and temporary lifetimes | Emits assembly for the supplied cases. |
| Overloads, references, default arguments, overloaded operators, and static members | Emits assembly for the supplied cases. |
| Virtual calls and destructors, multiple inheritance, and conversion to a virtual base | Emits assembly for the supplied cases. |
| Array `new` and `delete`, member pointers, and C language linkage | Emits assembly for the supplied cases. |
| Class and function templates and `try`, `throw`, and `catch` | Produces a diagnostic. |
| Namespaces, `using`, `dynamic_cast`, `typeid`, `static_cast`, built-in `bool` and `wchar_t`, and `explicit` | Produces a diagnostic in the corresponding example. |

[C++ examples](../tools/audit/dialects).

Member-pointer representation depends on the class's inheritance model.
For the tested single, multiple, and virtual-inheritance cases, the target
sizes are as follows. [Member-pointer example](../tools/audit/dialects/cxx20_member_pointer_widths.i).

| Inheritance | Pointer to a data member | Pointer to a member function |
| --- | ---: | ---: |
| Single | 4 bytes | 4 bytes |
| Multiple | 4 bytes | 8 bytes |
| Virtual bases | 8 bytes | 12 bytes |

Keep member-pointer declarations and type layouts consistent across
translation units. Use `extern "C"` on declarations that must share C
symbol names with other translation units. [C linkage example](../tools/audit/dialects/cxx21_c_language_linkage.i).

## Qualification scope

The feature tables describe observed parsing, diagnostics, and assembly
generation. The release qualifies these cases at the compiler boundary.
The preprocessor, assembler, linker, target libraries, and target execution
require their own checks. [Compiler verification](../README.md#verify).
