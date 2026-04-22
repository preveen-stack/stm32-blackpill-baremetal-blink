	.cpu cortex-m4
	.arch armv7e-m
	.fpu softvfp
	.eabi_attribute 20, 1
	.eabi_attribute 21, 1
	.eabi_attribute 23, 3
	.eabi_attribute 24, 1
	.eabi_attribute 25, 1
	.eabi_attribute 26, 1
	.eabi_attribute 30, 6
	.eabi_attribute 34, 1
	.eabi_attribute 18, 4
	.file	"main.c"
	.text
	.global	sys_tick
	.bss
	.align	2
	.type	sys_tick, %object
	.size	sys_tick, 4
sys_tick:
	.space	4
	.text
	.align	1
	.global	SysTick_Handler
	.syntax unified
	.thumb
	.thumb_func
	.type	SysTick_Handler, %function
SysTick_Handler:
	@ args = 0, pretend = 0, frame = 0
	@ frame_needed = 1, uses_anonymous_args = 0
	@ link register save eliminated.
	push	{r7}
	add	r7, sp, #0
	ldr	r3, .L2
	ldr	r3, [r3]
	adds	r3, r3, #1
	ldr	r2, .L2
	str	r3, [r2]
	nop
	mov	sp, r7
	@ sp needed
	pop	{r7}
	bx	lr
.L3:
	.align	2
.L2:
	.word	sys_tick
	.size	SysTick_Handler, .-SysTick_Handler
	.align	1
	.global	systick_init
	.syntax unified
	.thumb
	.thumb_func
	.type	systick_init, %function
systick_init:
	@ args = 0, pretend = 0, frame = 16
	@ frame_needed = 1, uses_anonymous_args = 0
	@ link register save eliminated.
	push	{r7}
	sub	sp, sp, #20
	add	r7, sp, #0
	str	r0, [r7, #4]
	ldr	r3, [r7, #4]
	ldr	r2, .L5
	umull	r2, r3, r2, r3
	lsrs	r3, r3, #6
	subs	r3, r3, #1
	str	r3, [r7, #12]
	ldr	r2, .L5+4
	ldr	r3, [r7, #12]
	str	r3, [r2]
	ldr	r3, .L5+8
	movs	r2, #0
	str	r2, [r3]
	ldr	r3, .L5+12
	movs	r2, #7
	str	r2, [r3]
	nop
	adds	r7, r7, #20
	mov	sp, r7
	@ sp needed
	pop	{r7}
	bx	lr
.L6:
	.align	2
.L5:
	.word	274877907
	.word	-536813548
	.word	-536813544
	.word	-536813552
	.size	systick_init, .-systick_init
	.align	1
	.global	delay_ms
	.syntax unified
	.thumb
	.thumb_func
	.type	delay_ms, %function
delay_ms:
	@ args = 0, pretend = 0, frame = 16
	@ frame_needed = 1, uses_anonymous_args = 0
	@ link register save eliminated.
	push	{r7}
	sub	sp, sp, #20
	add	r7, sp, #0
	str	r0, [r7, #4]
	ldr	r3, .L9
	ldr	r3, [r3]
	str	r3, [r7, #12]
	nop
.L8:
	ldr	r3, .L9
	ldr	r2, [r3]
	ldr	r3, [r7, #12]
	subs	r3, r2, r3
	ldr	r2, [r7, #4]
	cmp	r2, r3
	bhi	.L8
	nop
	nop
	adds	r7, r7, #20
	mov	sp, r7
	@ sp needed
	pop	{r7}
	bx	lr
.L10:
	.align	2
.L9:
	.word	sys_tick
	.size	delay_ms, .-delay_ms
	.align	1
	.global	toggle_led
	.syntax unified
	.thumb
	.thumb_func
	.type	toggle_led, %function
toggle_led:
	@ args = 0, pretend = 0, frame = 0
	@ frame_needed = 1, uses_anonymous_args = 0
	@ link register save eliminated.
	push	{r7}
	add	r7, sp, #0
	ldr	r3, .L12
	ldr	r3, [r3]
	ldr	r2, .L12
	eor	r3, r3, #8192
	str	r3, [r2]
	nop
	mov	sp, r7
	@ sp needed
	pop	{r7}
	bx	lr
.L13:
	.align	2
.L12:
	.word	1073874964
	.size	toggle_led, .-toggle_led
	.align	1
	.global	main
	.syntax unified
	.thumb
	.thumb_func
	.type	main, %function
main:
	@ args = 0, pretend = 0, frame = 8
	@ frame_needed = 1, uses_anonymous_args = 0
	push	{r7, lr}
	sub	sp, sp, #8
	add	r7, sp, #0
	ldr	r3, .L17
	ldr	r3, [r3]
	ldr	r2, .L17
	orr	r3, r3, #4
	str	r3, [r2]
	ldr	r3, .L17+4
	ldr	r3, [r3]
	ldr	r2, .L17+4
	bic	r3, r3, #201326592
	str	r3, [r2]
	ldr	r3, .L17+4
	ldr	r3, [r3]
	ldr	r2, .L17+4
	orr	r3, r3, #67108864
	str	r3, [r2]
	ldr	r3, .L17+8
	ldr	r3, [r3]
	ldr	r2, .L17+8
	bic	r3, r3, #8192
	str	r3, [r2]
	ldr	r3, .L17+12
	ldr	r3, [r3]
	ldr	r2, .L17+12
	bic	r3, r3, #201326592
	str	r3, [r2]
	ldr	r3, .L17+16
	ldr	r3, [r3]
	ldr	r2, .L17+16
	bic	r3, r3, #201326592
	str	r3, [r2]
	ldr	r0, .L17+20
	bl	systick_init
	movs	r3, #0
	str	r3, [r7, #4]
.L16:
	ldr	r3, .L17+24
	ldr	r2, [r3]
	ldr	r3, [r7, #4]
	subs	r3, r2, r3
	cmp	r3, #500
	bcc	.L16
	ldr	r3, .L17+24
	ldr	r3, [r3]
	str	r3, [r7, #4]
	bl	toggle_led
	b	.L16
.L18:
	.align	2
.L17:
	.word	1073887280
	.word	1073874944
	.word	1073874948
	.word	1073874952
	.word	1073874956
	.word	16000000
	.word	sys_tick
	.size	main, .-main
	.ident	"GCC: (Arm GNU Toolchain 14.2.Rel1 (Build arm-14.52)) 14.2.1 20241119"
