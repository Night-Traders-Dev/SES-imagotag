/**
 * @file startup.s
 * @brief ARM Cortex-M Startup Code for SES-imagotag E300
 * 
 * This file contains the startup code for the ARM Cortex-M processor
 * in the Qualcomm QCC710 SoC. It sets up the vector table, initializes
 * memory, and calls the main application.
 */

.syntax unified
.cpu cortex-m0plus
.fpu softvfp
.thumb

/* Global symbols */
.global Reset_Handler
.global Default_Handler
.global __StackTop
.global __StackLimit

/* Vector Table
 * This gets placed at the beginning of flash memory (0x00010000 for application)
 * The first entry is the initial stack pointer value.
 */
.section .isr_vector, "a"
.align 2
.global g_pfnVectors
g_pfnVectors:
    .word   __StackTop                /* Initial Stack Pointer */
    .word   Reset_Handler             /* Reset Handler */
    .word   NMI_Handler               /* NMI Handler */
    .word   HardFault_Handler         /* Hard Fault Handler */
    .word   MemManage_Handler         /* MPU Fault Handler */
    .word   BusFault_Handler          /* Bus Fault Handler */
    .word   UsageFault_Handler        /* Usage Fault Handler */
    .word   0                         /* Reserved */
    .word   0                         /* Reserved */
    .word   0                         /* Reserved */
    .word   0                         /* Reserved */
    .word   SVC_Handler               /* SVCall Handler */
    .word   DebugMon_Handler          /* Debug Monitor Handler */
    .word   0                         /* Reserved */
    .word   PendSV_Handler            /* PendSV Handler */
    .word   SysTick_Handler           /* SysTick Handler */

    /* External Interrupts
     * These will be filled in as hardware is analyzed
     */
    .word   WWDG_IRQHandler           /* Window WatchDog */
    .word   PVD_IRQHandler            /* PVD through EXTI Line detect */
    .word   TAMPER_IRQHandler         /* Tamper */
    .word   RTC_IRQHandler            /* RTC */
    .word   FLASH_IRQHandler          /* Flash */
    .word   RCC_IRQHandler            /* RCC */
    .word   EXTI0_IRQHandler          /* EXTI Line0 */
    .word   EXTI1_IRQHandler          /* EXTI Line1 */
    .word   EXTI2_IRQHandler          /* EXTI Line2 */
    .word   EXTI3_IRQHandler          /* EXTI Line3 */
    .word   EXTI4_IRQHandler          /* EXTI Line4 */
    .word   DMA1_Channel1_IRQHandler  /* DMA1 Channel 1 */
    .word   DMA1_Channel2_IRQHandler  /* DMA1 Channel 2 */
    .word   DMA1_Channel3_IRQHandler  /* DMA1 Channel 3 */
    .word   DMA1_Channel4_IRQHandler  /* DMA1 Channel 4 */
    .word   DMA1_Channel5_IRQHandler  /* DMA1 Channel 5 */
    .word   DMA1_Channel6_IRQHandler  /* DMA1 Channel 6 */
    .word   DMA1_Channel7_IRQHandler  /* DMA1 Channel 7 */
    .word   ADC1_2_IRQHandler         /* ADC1 & ADC2 */
    .word   USB_HP_CAN1_TX_IRQHandler /* USB High Priority or CAN1 TX */
    .word   USB_LP_CAN1_RX_IRQHandler /* USB Low  Priority or CAN1 RX */
    .word   CAN1_RX1_IRQHandler       /* CAN1 RX1 */
    .word   CAN1_SCE_IRQHandler       /* CAN1 SCE */
    .word   EXTI9_5_IRQHandler        /* External Line[9:5]s */
    .word   TIM1_BRK_IRQHandler       /* TIM1 Break */
    .word   TIM1_UP_IRQHandler        /* TIM1 Update */
    .word   TIM1_TRG_COM_IRQHandler   /* TIM1 Trigger and Commutation */
    .word   TIM1_CC_IRQHandler        /* TIM1 Capture Compare */
    .word   TIM2_IRQHandler           /* TIM2 */
    .word   TIM3_IRQHandler           /* TIM3 */
    .word   TIM4_IRQHandler           /* TIM4 */
    .word   I2C1_EV_IRQHandler        /* I2C1 Event */
    .word   I2C1_ER_IRQHandler        /* I2C1 Error */
    .word   I2C2_EV_IRQHandler        /* I2C2 Event */
    .word   I2C2_ER_IRQHandler        /* I2C2 Error */
    .word   SPI1_IRQHandler           /* SPI1 */
    .word   SPI2_IRQHandler           /* SPI2 */
    .word   USART1_IRQHandler         /* USART1 */
    .word   USART2_IRQHandler         /* USART2 */
    .word   USART3_IRQHandler         /* USART3 */
    .word   EXTI15_10_IRQHandler      /* External Line[15:10]s */
    .word   RTCAlarm_IRQHandler       /* RTC Alarm through EXTI Line */
    .word   USBWakeUp_IRQHandler      /* USB Wakeup from suspend */
    .word   TIM8_BRK_IRQHandler       /* TIM8 Break */
    .word   TIM8_UP_IRQHandler        /* TIM8 Update */
    .word   TIM8_TRG_COM_IRQHandler   /* TIM8 Trigger and Commutation */
    .word   TIM8_CC_IRQHandler        /* TIM8 Capture Compare */
    .word   ADC3_IRQHandler           /* ADC3 */
    .word   FSMC_IRQHandler           /* FSMC */
    .word   SDIO_IRQHandler           /* SDIO */
    .word   TIM5_IRQHandler           /* TIM5 */
    .word   SPI3_IRQHandler           /* SPI3 */
    .word   UART4_IRQHandler          /* UART4 */
    .word   UART5_IRQHandler          /* UART5 */
    .word   TIM6_IRQHandler           /* TIM6 */
    .word   TIM7_IRQHandler           /* TIM7 */
    .word   DMA2_Channel1_IRQHandler  /* DMA2 Channel1 */
    .word   DMA2_Channel2_IRQHandler  /* DMA2 Channel2 */
    .word   DMA2_Channel3_IRQHandler  /* DMA2 Channel3 */
    .word   DMA2_Channel4_5_IRQHandler /* DMA2 Channel4 & Channel5 */

    /* Add more interrupt vectors as needed for QCC710 */

/* Weak handler definitions for all interrupts */
.weak   NMI_Handler
.thumb_set NMI_Handler,Default_Handler

.weak   HardFault_Handler
.thumb_set HardFault_Handler,Default_Handler

.weak   MemManage_Handler
.thumb_set MemManage_Handler,Default_Handler

.weak   BusFault_Handler
.thumb_set BusFault_Handler,Default_Handler

.weak   UsageFault_Handler
.thumb_set UsageFault_Handler,Default_Handler

.weak   SVC_Handler
.thumb_set SVC_Handler,Default_Handler

.weak   DebugMon_Handler
.thumb_set DebugMon_Handler,Default_Handler

.weak   PendSV_Handler
.thumb_set PendSV_Handler,Default_Handler

.weak   SysTick_Handler
.thumb_set SysTick_Handler,Default_Handler

/* External interrupt weak handlers */
.weak   WWDG_IRQHandler
.thumb_set WWDG_IRQHandler,Default_Handler

.weak   PVD_IRQHandler
.thumb_set PVD_IRQHandler,Default_Handler

.weak   TAMPER_IRQHandler
.thumb_set TAMPER_IRQHandler,Default_Handler

.weak   RTC_IRQHandler
.thumb_set RTC_IRQHandler,Default_Handler

.weak   FLASH_IRQHandler
.thumb_set FLASH_IRQHandler,Default_Handler

.weak   RCC_IRQHandler
.thumb_set RCC_IRQHandler,Default_Handler

.weak   EXTI0_IRQHandler
.thumb_set EXTI0_IRQHandler,Default_Handler

.weak   EXTI1_IRQHandler
.thumb_set EXTI1_IRQHandler,Default_Handler

.weak   EXTI2_IRQHandler
.thumb_set EXTI2_IRQHandler,Default_Handler

.weak   EXTI3_IRQHandler
.thumb_set EXTI3_IRQHandler,Default_Handler

.weak   EXTI4_IRQHandler
.thumb_set EXTI4_IRQHandler,Default_Handler

.weak   DMA1_Channel1_IRQHandler
.thumb_set DMA1_Channel1_IRQHandler,Default_Handler

.weak   DMA1_Channel2_IRQHandler
.thumb_set DMA1_Channel2_IRQHandler,Default_Handler

.weak   DMA1_Channel3_IRQHandler
.thumb_set DMA1_Channel3_IRQHandler,Default_Handler

.weak   DMA1_Channel4_IRQHandler
.thumb_set DMA1_Channel4_IRQHandler,Default_Handler

.weak   DMA1_Channel5_IRQHandler
.thumb_set DMA1_Channel5_IRQHandler,Default_Handler

.weak   DMA1_Channel6_IRQHandler
.thumb_set DMA1_Channel6_IRQHandler,Default_Handler

.weak   DMA1_Channel7_IRQHandler
.thumb_set DMA1_Channel7_IRQHandler,Default_Handler

.weak   ADC1_2_IRQHandler
.thumb_set ADC1_2_IRQHandler,Default_Handler

.weak   USB_HP_CAN1_TX_IRQHandler
.thumb_set USB_HP_CAN1_TX_IRQHandler,Default_Handler

.weak   USB_LP_CAN1_RX_IRQHandler
.thumb_set USB_LP_CAN1_RX_IRQHandler,Default_Handler

.weak   CAN1_RX1_IRQHandler
.thumb_set CAN1_RX1_IRQHandler,Default_Handler

.weak   CAN1_SCE_IRQHandler
.thumb_set CAN1_SCE_IRQHandler,Default_Handler

.weak   EXTI9_5_IRQHandler
.thumb_set EXTI9_5_IRQHandler,Default_Handler

.weak   TIM1_BRK_IRQHandler
.thumb_set TIM1_BRK_IRQHandler,Default_Handler

.weak   TIM1_UP_IRQHandler
.thumb_set TIM1_UP_IRQHandler,Default_Handler

.weak   TIM1_TRG_COM_IRQHandler
.thumb_set TIM1_TRG_COM_IRQHandler,Default_Handler

.weak   TIM1_CC_IRQHandler
.thumb_set TIM1_CC_IRQHandler,Default_Handler

.weak   TIM2_IRQHandler
.thumb_set TIM2_IRQHandler,Default_Handler

.weak   TIM3_IRQHandler
.thumb_set TIM3_IRQHandler,Default_Handler

.weak   TIM4_IRQHandler
.thumb_set TIM4_IRQHandler,Default_Handler

.weak   I2C1_EV_IRQHandler
.thumb_set I2C1_EV_IRQHandler,Default_Handler

.weak   I2C1_ER_IRQHandler
.thumb_set I2C1_ER_IRQHandler,Default_Handler

.weak   I2C2_EV_IRQHandler
.thumb_set I2C2_EV_IRQHandler,Default_Handler

.weak   I2C2_ER_IRQHandler
.thumb_set I2C2_ER_IRQHandler,Default_Handler

.weak   SPI1_IRQHandler
.thumb_set SPI1_IRQHandler,Default_Handler

.weak   SPI2_IRQHandler
.thumb_set SPI2_IRQHandler,Default_Handler

.weak   USART1_IRQHandler
.thumb_set USART1_IRQHandler,Default_Handler

.weak   USART2_IRQHandler
.thumb_set USART2_IRQHandler,Default_Handler

.weak   USART3_IRQHandler
.thumb_set USART3_IRQHandler,Default_Handler

.weak   EXTI15_10_IRQHandler
.thumb_set EXTI15_10_IRQHandler,Default_Handler

.weak   RTCAlarm_IRQHandler
.thumb_set RTCAlarm_IRQHandler,Default_Handler

.weak   USBWakeUp_IRQHandler
.thumb_set USBWakeUp_IRQHandler,Default_Handler

.weak   TIM8_BRK_IRQHandler
.thumb_set TIM8_BRK_IRQHandler,Default_Handler

.weak   TIM8_UP_IRQHandler
.thumb_set TIM8_UP_IRQHandler,Default_Handler

.weak   TIM8_TRG_COM_IRQHandler
.thumb_set TIM8_TRG_COM_IRQHandler,Default_Handler

.weak   TIM8_CC_IRQHandler
.thumb_set TIM8_CC_IRQHandler,Default_Handler

.weak   ADC3_IRQHandler
.thumb_set ADC3_IRQHandler,Default_Handler

.weak   FSMC_IRQHandler
.thumb_set FSMC_IRQHandler,Default_Handler

.weak   SDIO_IRQHandler
.thumb_set SDIO_IRQHandler,Default_Handler

.weak   TIM5_IRQHandler
.thumb_set TIM5_IRQHandler,Default_Handler

.weak   SPI3_IRQHandler
.thumb_set SPI3_IRQHandler,Default_Handler

.weak   UART4_IRQHandler
.thumb_set UART4_IRQHandler,Default_Handler

.weak   UART5_IRQHandler
.thumb_set UART5_IRQHandler,Default_Handler

.weak   TIM6_IRQHandler
.thumb_set TIM6_IRQHandler,Default_Handler

.weak   TIM7_IRQHandler
.thumb_set TIM7_IRQHandler,Default_Handler

.weak   DMA2_Channel1_IRQHandler
.thumb_set DMA2_Channel1_IRQHandler,Default_Handler

.weak   DMA2_Channel2_IRQHandler
.thumb_set DMA2_Channel2_IRQHandler,Default_Handler

.weak   DMA2_Channel3_IRQHandler
.thumb_set DMA2_Channel3_IRQHandler,Default_Handler

.weak   DMA2_Channel4_5_IRQHandler
.thumb_set DMA2_Channel4_5_IRQHandler,Default_Handler

/**
 * @brief Default interrupt handler.
 * This function is called when an interrupt occurs without a specific handler.
 * It enters an infinite loop to catch unexpected interrupts.
 */
.section .text.Default_Handler,"ax",%progbits
Default_Handler:
Infinite_Loop:
    b   Infinite_Loop
    .size   Default_Handler, .-Default_Handler

/**
 * @brief Reset Handler
 * This is the entry point after reset. It initializes data and BSS sections,
 * calls SystemInit, and then calls main().
 */
.section .text.Reset_Handler
.weak Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
    /* Initialize data section */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
    
    /* Check if data needs to be copied */
    cmp r1, r2
    beq init_bss
    
copy_data_loop:
    cmp r1, r2
    bge init_bss
    ldr r3, [r0], #4
    str r3, [r1], #4
    b copy_data_loop

init_bss:
    /* Initialize BSS section to zero */
    ldr r0, =_sbss
    ldr r1, =_ebss
    
    /* Check if BSS needs to be cleared */
    cmp r0, r1
    beq call_system_init
    
    mov r2, #0
    
clear_bss_loop:
    cmp r0, r1
    bge call_system_init
    str r2, [r0], #4
    b clear_bss_loop

call_system_init:
    /* Call SystemInit function */
    bl SystemInit

    /* Call main function */
    bl main

    /* If main returns, loop forever */
    b .

    .size Reset_Handler, .-Reset_Handler

/**
 * @brief System initialization function.
 * This function sets up the system clock and other basic system features.
 * It's defined as weak so it can be overridden by the application.
 */
.section .text.SystemInit
.weak SystemInit
.type SystemInit, %function
SystemInit:
    /* Basic system initialization - can be overridden by application */
    bx lr
    .size SystemInit, .-SystemInit

/* Stack and heap boundaries */
.section .stack
.align 3
__StackLimit:
    .space 0x2000  /* 8KB stack */
__StackTop:

.section .heap
.align 3
__HeapBase:
    .space 0x2000  /* 8KB heap */
__HeapLimit:

/* Provide symbols for C code */
.global __StackTop
.global __StackLimit
.global __HeapBase
.global __HeapLimit