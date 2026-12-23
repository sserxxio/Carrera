"main":
        push    rbp							//Inicilizacion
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
.L9:
        mov     DWORD PTR [rbp-8], -100000
        jmp     .L3
.L8:
        mov     DWORD PTR [rbp-4], -100000
        jmp     .L4
.L7:
		cmp     DWORD PTR [rbp-4], 0 		//Aqui se hace la comprobacion, se salta al L5 (else) si ocurre
		je      .L5
		cmp     DWORD PTR [rbp-8], 0
		je      .L5
		mov     eax, DWORD PTR [rbp-8] 		//Esto es el if
        add     eax, 1
        imul    edx, eax, 200000
        mov     eax, DWORD PTR [rbp-4]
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
        add     eax, 1
        imul    edx, eax, 200000
        mov     eax, DWORD PTR [rbp-4]
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        divss   xmm0, xmm1
        movss   DWORD PTR [rax], xmm0
        jmp     .L6 						//Aqui se salta el else
.L5:
        mov     eax, DWORD PTR [rbp-8]		//El else
        add     eax, 1
        imul    edx, eax, 200000
        mov     eax, DWORD PTR [rbp-4]
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-24]
        add     rax, rdx
        movss   xmm0, DWORD PTR [rax]
        mov     eax, DWORD PTR [rbp-8]
        add     eax, 1
        imul    edx, eax, 200000
        mov     eax, DWORD PTR [rbp-4]
        add     eax, edx
        cdqe
        lea     rdx, [0+rax*4]
        mov     rax, QWORD PTR [rbp-32]
        add     rax, rdx
        addss   xmm0, xmm0
        movss   DWORD PTR [rax], xmm0
.L6:
        add     DWORD PTR [rbp-4], 1		//Volvemos al for
.L4:
        cmp     DWORD PTR [rbp-4], 99999
        jle     .L7							//Entramos al bucle I
        add     DWORD PTR [rbp-8], 1
.L3:
        cmp     DWORD PTR [rbp-8], 99999
        jle     .L8							//Entramos al bucle J
        add     DWORD PTR [rbp-12], 1
.L2:
        cmp     DWORD PTR [rbp-12], 9999
        jle     .L9							//Entramos al bucle de ITER
        mov     eax, 0
        leave								//Salimos del programa
        ret