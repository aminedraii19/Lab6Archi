#include <dos.h>
#include <conio.h>
#include <iostream.h>
#include <stdio.h>

void interrupt(*old_intF0)(...);
void interrupt(*old_int0)(...);

// ---------------------- SOFTWARE INTERRUPT ----------------------
void interrupt my_intF0(...)
{
    // Use both cout and printf to ensure output
    cout << "=== SOFTWARE INTERRUPT (INT 0xF0) ===\r\n";
    printf("=== SOFTWARE INTERRUPT (INT 0xF0) ===\n");

    // Flush output
    cout.flush();
    fflush(stdout);

    // Simple stack analysis
    unsigned int ss_val, sp_val;
    asm{
        mov ax, ss
        mov ss_val, ax
        mov ax, sp
        mov sp_val, ax
    }

    unsigned int far* stack = (unsigned int far*) MK_FP(ss_val, sp_val);
    cout << "- FLAGS: " << stack[2] << "\r\n";
    cout << "- CS: " << stack[1] << "\r\n";
    cout << "- IP: " << stack[0] << "\r\n\r\n";
    cout.flush();
}

// ---------------------- DIVIDE BY ZERO EXCEPTION ----------------------
void interrupt divide_zero(...)
{
    cout << "=== DIVIDE BY ZERO EXCEPTION ===\r\n";
    printf("=== DIVIDE BY ZERO EXCEPTION ===\n");
    cout.flush();
    fflush(stdout);

    // Stack analysis
    unsigned int ss_val, sp_val;
    asm{
        mov ax, ss
        mov ss_val, ax
        mov ax, sp
        mov sp_val, ax
    }

    unsigned int far* stack = (unsigned int far*) MK_FP(ss_val, sp_val);
    cout << "- FLAGS: " << stack[2] << "\r\n";
    cout << "- CS: " << stack[1] << "\r\n";
    cout << "- IP: " << stack[0] << "\r\n";
    cout.flush();

    // Skip the DIV instruction (2 bytes)
    stack[0] += 2;

    cout << "DIV instruction skipped.\r\n\r\n";
    cout.flush();

    // Restore original interrupt vector
    disable();
    setvect(0, old_int0);
    enable();
}

// ---------------------- MAIN ----------------------
void main()
{
    clrscr();

    // Use both cout and printf for important messages
    cout << "LAB 6 - INTERRUPTS AND EXCEPTIONS\r\n\r\n";
    //  printf("LAB 6 - INTERRUPTS AND EXCEPTIONS\n\n");
    cout.flush();
    fflush(stdout);

    // Test 1: Software Interrupt
    cout << "1. TESTING SOFTWARE INTERRUPT\r\n";
    //  printf("1. TESTING SOFTWARE INTERRUPT\n");
    cout << "Calling software interrupt 0xF0...\r\n";
    cout.flush();

    old_intF0 = getvect(0xF0);
    disable();
    setvect(0xF0, my_intF0);
    enable();

    geninterrupt(0xF0);

    disable();
    setvect(0xF0, old_intF0);
    enable();

    cout << "Software interrupt test complete.\r\n\r\n";
    cout.flush();

    // Test 2: Divide by Zero Exception
    cout << "2. TESTING DIVIDE BY ZERO EXCEPTION\r\n";
    // printf("2. TESTING DIVIDE BY ZERO EXCEPTION\n");
    cout << "Setting up divide by zero handler...\r\n";
    cout.flush();

    old_int0 = getvect(0);
    disable();
    setvect(0, divide_zero);
    enable();

    cout << "Attempting division by zero...\r\n";
    cout.flush();

    // Cause divide by zero
    asm{
        mov ax, 100
        mov bx, 0
        idiv bx
        nop
        nop
    }

    cout << "Divide by zero test complete.\r\n";
    cout.flush();

    cout << "\r\nAll tests finished. Press any key to exit...\r\n";
    cout.flush();
    getch();
}
