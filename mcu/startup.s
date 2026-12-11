.syntax unified
.cpu cortex-m7
.thumb

.section .isr_vector, "a", %progbits
.word _estack
.word Reset_Handler

.section .text
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func
Reset_Handler:
    /* 1. Copy .data from Flash (_sidata) to SRAM (_sdata.._edata) */
    ldr r0, =_sdata
    ldr r1, =_edata
    ldr r2, =_sidata
copy_data_loop:
    cmp r0, r1
    bhs copy_data_done
    ldr r3, [r2], #4
    str r3, [r0], #4
    b copy_data_loop
copy_data_done:

    /* 2. Zero-fill .bss in SRAM (_sbss.._ebss) */
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0
zero_bss_loop:
    cmp r0, r1
    bhs zero_bss_done
    str r2, [r0], #4
    b zero_bss_loop
zero_bss_done:

    /* 3. Enter C main() and trap if it ever returns */
    bl main
hang:
    b hang
