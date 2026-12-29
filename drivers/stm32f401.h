/* stm32f401.h - TinyOS-4: register definitions for STM32F401RE (RM0368) */
#ifndef STM32F401_H
#define STM32F401_H

#include <stdint.h>
#include <stddef.h>

/* ---------- RCC: Reset and Clock Control ---------- */
typedef struct {
    volatile uint32_t CR;          /* 0x00 */
    volatile uint32_t PLLCFGR;     /* 0x04 */
    volatile uint32_t CFGR;        /* 0x08 */
    volatile uint32_t CIR;         /* 0x0C */
    volatile uint32_t AHB1RSTR;    /* 0x10 */
    volatile uint32_t AHB2RSTR;    /* 0x14 */
    uint32_t          RESERVED0[2];/* 0x18-0x1C */
    volatile uint32_t APB1RSTR;    /* 0x20 */
    volatile uint32_t APB2RSTR;    /* 0x24 */
    uint32_t          RESERVED1[2];/* 0x28-0x2C */
    volatile uint32_t AHB1ENR;     /* 0x30 */
    volatile uint32_t AHB2ENR;     /* 0x34 */
    uint32_t          RESERVED2[2];/* 0x38-0x3C */
    volatile uint32_t APB1ENR;     /* 0x40 */
    volatile uint32_t APB2ENR;     /* 0x44 */
} RCC_t;

/* ---------- GPIO ---------- */
typedef struct {
    volatile uint32_t MODER;       /* 0x00 */
    volatile uint32_t OTYPER;      /* 0x04 */
    volatile uint32_t OSPEEDR;     /* 0x08 */
    volatile uint32_t PUPDR;       /* 0x0C */
    volatile uint32_t IDR;         /* 0x10 */
    volatile uint32_t ODR;         /* 0x14 */
    volatile uint32_t BSRR;        /* 0x18 */
    volatile uint32_t LCKR;        /* 0x1C */
    volatile uint32_t AFR[2];      /* 0x20-0x24 */
} GPIO_t;

/* ---------- Base addresses ---------- */
#define RCC    ((RCC_t  *)0x40023800)
#define GPIOA  ((GPIO_t *)0x40020000)
#define GPIOB  ((GPIO_t *)0x40020400)
#define GPIOC  ((GPIO_t *)0x40020800)

/* ---------- Bits ---------- */
#define RCC_AHB1ENR_GPIOAEN  (1U << 0)
#define RCC_AHB1ENR_GPIOBEN  (1U << 1)
#define RCC_AHB1ENR_GPIOCEN  (1U << 2)

/* ---------- בדיקה בזמן קימפול: השדות בהיסטים הנכונים ---------- */
_Static_assert(offsetof(RCC_t, AHB1ENR) == 0x30, "RCC AHB1ENR offset");
_Static_assert(offsetof(RCC_t, APB1ENR) == 0x40, "RCC APB1ENR offset");
_Static_assert(offsetof(GPIO_t, ODR)    == 0x14, "GPIO ODR offset");
_Static_assert(offsetof(GPIO_t, AFR)    == 0x20, "GPIO AFR offset");

/* ---------- USART ---------- */
typedef struct {
    volatile uint32_t SR;          /* 0x00  Status */
    volatile uint32_t DR;          /* 0x04  Data */
    volatile uint32_t BRR;         /* 0x08  Baud rate */
    volatile uint32_t CR1;         /* 0x0C  Control 1 */
    volatile uint32_t CR2;         /* 0x10  Control 2 */
    volatile uint32_t CR3;         /* 0x14  Control 3 */
    volatile uint32_t GTPR;        /* 0x18 */
} USART_t;

#define USART2  ((USART_t *)0x40004400)

#define RCC_APB1ENR_USART2EN  (1U << 17)

#define USART_SR_RXNE   (1U << 5)    /* הגיע תו */
#define USART_SR_TXE    (1U << 7)    /* מוכן לתו הבא */
#define USART_CR1_RE    (1U << 2)    /* הפעלת קבלה */
#define USART_CR1_TE    (1U << 3)    /* הפעלת שליחה */
#define USART_CR1_UE    (1U << 13)   /* הפעלת ה-USART */

_Static_assert(offsetof(USART_t, CR1) == 0x0C, "USART CR1 offset");

#define USART_CR1_RXNEIE  (1U << 5)     /* פסיקה כשמגיע תו */

/* ---------- NVIC ---------- */
#define NVIC_ISER    ((volatile uint32_t *)0xE000E100)
#define USART2_IRQn  38U

/* ---------- SysTick (ARM core) ---------- */
typedef struct {
    volatile uint32_t CTRL;    /* 0x00 */
    volatile uint32_t LOAD;    /* 0x04 */
    volatile uint32_t VAL;     /* 0x08 */
    volatile uint32_t CALIB;   /* 0x0C */
} SysTick_t;

#define SYSTICK  ((SysTick_t *)0xE000E010)

#define SYSTICK_CTRL_ENABLE     (1U << 0)
#define SYSTICK_CTRL_TICKINT    (1U << 1)
#define SYSTICK_CTRL_CLKSOURCE  (1U << 2)

/* ---------- SCB (ARM core) ---------- */
#define SCB_ICSR            (*(volatile uint32_t *)0xE000ED04)
#define SCB_SHPR3           (*(volatile uint32_t *)0xE000ED20)
#define SCB_ICSR_PENDSVSET  (1U << 28)

#endif /* STM32F401_H */