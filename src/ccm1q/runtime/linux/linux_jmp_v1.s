/* Save the x86 continuation at the cdecl boundary. The C runtime initializes
 * the rest of the 64-byte MSVC jump buffer with the active scope. */
.text
.globl rt_setjmp3
.type rt_setjmp3,@function
rt_setjmp3:
 mov 4(%esp),%ecx
 mov %ebp,0(%ecx)
 mov %ebx,4(%ecx)
 mov %edi,8(%ecx)
 mov %esi,12(%ecx)
 mov %esp,16(%ecx)
 mov (%esp),%edx
 mov %edx,20(%ecx)
 jmp rt_save_jump_seh
.size rt_setjmp3,.-rt_setjmp3
.globl rt_longjmp
.type rt_longjmp,@function
rt_longjmp:
 push 4(%esp)
 call rt_prepare_longjmp
 add $4,%esp
 mov 4(%esp),%ecx
 mov 8(%esp),%eax
 test %eax,%eax
 jne 1f
 inc %eax
1:
 mov 0(%ecx),%ebp
 mov 4(%ecx),%ebx
 mov 8(%ecx),%edi
 mov 12(%ecx),%esi
 mov 16(%ecx),%esp
 add $4,%esp
 jmp *20(%ecx)
.size rt_longjmp,.-rt_longjmp

/* rt_nlg_notify reads the Win32 parent frame argument at EBP+8. rt_nlg_notify1
 * supplies the reason in ECX. Both preserve the entry registers and
 * flags and discard the legacy stack argument. */
.globl rt_nlg_notify
.type rt_nlg_notify,@function
rt_nlg_notify:
 push %ecx
 mov 8(%ebp),%ecx
 jmp .Lnlg_record
.size rt_nlg_notify,.-rt_nlg_notify
.globl rt_nlg_notify1
.type rt_nlg_notify1,@function
rt_nlg_notify1:
 push %ecx
.Lnlg_record:
 pushfl
 pushal
 cld
 push %ebp
 push %ecx
 push %eax
 call rt_record_nlg_event
 add $12,%esp
 popal
 popfl
 pop %ecx
 ret $4
.size rt_nlg_notify1,.-rt_nlg_notify1
.section .note.GNU-stack,"",@progbits
