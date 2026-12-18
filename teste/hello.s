.intel_syntax noprefix
.global main
.extern GetStdHandle
.extern WriteConsoleA
.extern ExitProcess

.section .data
    msg: .ascii "Hello, World!\r\n"
    msg_len = . - msg

.section .bss
    written: .space 4

.section .text
main:
    sub rsp, 40                 # Allocate 32 bytes shadow space + 8 bytes stack alignment

    # GetStdHandle(STD_OUTPUT_HANDLE = -11)
    mov ecx, -11
    call GetStdHandle

    # WriteConsoleA(handle, &msg, msg_len, &written, NULL)
    mov rcx, rax                # Handle returned by GetStdHandle
    lea rdx, [rip + msg]        # Pointer to message
    mov r8d, msg_len            # Message length
    lea r9, [rip + written]     # Bytes written output
    mov qword ptr [rsp + 32], 0 # 5th argument (lpReserved = NULL) on stack
    call WriteConsoleA

    # ExitProcess(0)
    xor ecx, ecx
    call ExitProcess
