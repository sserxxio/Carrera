"main":
        push    rbp
        mov     rbp, rsp
        sub     rsp, 32
        movabs  rax, 5381177344
        mov     rdi, rax
        call    "malloc"
        mov     QWORD PTR [rbp-24], rax
        movabs  rax, 5381177344
        mov     rdi, rax
        call    "malloc"
        mov     QWORD PTR [rbp-32], rax
        mov     DWORD PTR [rbp-12], 0
        jmp     .L2
.L21:
        mov     DWORD PTR [rbp-8], -100000
        jmp     .L3
.L8:
        mov     DWORD PTR [rbp-4], -100000
        jmp     .L4
.L5:
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-4]
        imul    eax, DWORD PTR [rbp-8]
        pxor    xmm1, xmm1
        cvtsi2ss        xmm1, eax
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        divss   xmm0, xmm1
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-4], 1
.L4:
        cmp     DWORD PTR [rbp-4], 0
        js      .L5
        mov     DWORD PTR [rbp-4], 1
        jmp     .L6
.L7:
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-4]
        imul    eax, DWORD PTR [rbp-8]
        pxor    xmm1, xmm1
        cvtsi2ss        xmm1, eax
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        divss   xmm0, xmm1
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-4], 1
.L6:
        cmp     DWORD PTR [rbp-4], 99999
        jle     .L7
        add     DWORD PTR [rbp-8], 1
.L3:
        cmp     DWORD PTR [rbp-8], 0
        js      .L8
        mov     DWORD PTR [rbp-8], 1
        jmp     .L9
.L14:
        mov     DWORD PTR [rbp-4], -100000
        jmp     .L10
.L11:
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-4]
        imul    eax, DWORD PTR [rbp-8]
        pxor    xmm1, xmm1
        cvtsi2ss        xmm1, eax
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        divss   xmm0, xmm1
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-4], 1
.L10:
        cmp     DWORD PTR [rbp-4], 0
        js      .L11
        mov     DWORD PTR [rbp-4], 1
        jmp     .L12
.L13:
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-4]
        imul    eax, DWORD PTR [rbp-8]
        pxor    xmm1, xmm1
        cvtsi2ss        xmm1, eax
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        mov     edx, DWORD PTR [rbp-4]
        add     edx, 100000
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        divss   xmm0, xmm1
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-4], 1
.L12:
        cmp     DWORD PTR [rbp-4], 99999
        jle     .L13
        add     DWORD PTR [rbp-8], 1
.L9:
        cmp     DWORD PTR [rbp-8], 99999
        jle     .L14
        mov     DWORD PTR [rbp-4], -100000
        jmp     .L15
.L16:
        mov     eax, DWORD PTR [rbp-4]
        sub     eax, 1474736480
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-4]
        sub     eax, 1474736480
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        addss   xmm0, xmm0
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-4], 1
.L15:
        cmp     DWORD PTR [rbp-4], 99999
        jle     .L16
        mov     DWORD PTR [rbp-8], -100000
        jmp     .L17
.L18:
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        cdqe
        add     rax, 100000
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        cdqe
        add     rax, 100000
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        addss   xmm0, xmm0
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-8], 1
.L17:
        cmp     DWORD PTR [rbp-8], 0
        js      .L18
        mov     DWORD PTR [rbp-8], 1
        jmp     .L19
.L20:
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        cdqe
        add     rax, 100000
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 100000
        imul    eax, eax, 200000
        cdqe
        add     rax, 100000
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        addss   xmm0, xmm0
        movss   DWORD PTR [rax], xmm0
        add     DWORD PTR [rbp-8], 1
.L19:
        cmp     DWORD PTR [rbp-8], 99999
        jle     .L20
        add     DWORD PTR [rbp-12], 1
.L2:
        cmp     DWORD PTR [rbp-12], 9999
        jle     .L21
        mov     eax, 0
        leave
        ret