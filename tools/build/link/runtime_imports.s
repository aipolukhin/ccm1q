.data
.balign 4
.globl runtime_get_process_id
runtime_get_process_id:
.long rt_GetCurrentProcessId
.data
.balign 4
.globl console_input_events_import
console_input_events_import:
.long rt_GetNumberOfConsoleInputEvents
.section .note.GNU-stack,"",@progbits
