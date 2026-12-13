.data
.balign 4
.globl ccm_link_imp_getcurrentprocessid
ccm_link_imp_getcurrentprocessid:
.long rt_GetCurrentProcessId
.data
.balign 4
.globl ccm_link_imp_getnumberofconsoleinputevents
ccm_link_imp_getnumberofconsoleinputevents:
.long rt_GetNumberOfConsoleInputEvents
.section .note.GNU-stack,"",@progbits
