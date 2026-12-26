#pragma once
#include <stdint.h>
#include <stddef.h>

typedef enum { RESET = 0, SET = !RESET } FlagStatus, ITStatus;
typedef enum { DISABLE = 0, ENABLE = !DISABLE } FunctionalState;
typedef enum { ERROR = 0, SUCCESS = !ERROR } ErrorStatus;
typedef enum {
    NonMaskableInt_IRQn = -14,
    HardFault_IRQn = -13,
    MemoryManagement_IRQn = -12,
    BusFault_IRQn = -11,
    UsageFault_IRQn = -10,
    SVCall_IRQn = -5,
    DebugMonitor_IRQn = -4,
    PendSV_IRQn = -2,
    SysTick_IRQn = -1
} IRQn_Type;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t RESERVED0[2];
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t RESERVED2[2];
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
} RCC_TypeDef;

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t CRCPR;
    volatile uint32_t RXCRCR;
    volatile uint32_t TXCRCR;
    volatile uint32_t I2SCFGR;
    volatile uint32_t I2SPR;
} SPI_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t OAR1;
    volatile uint32_t OAR2;
    volatile uint32_t DR;
    volatile uint32_t SR1;
    volatile uint32_t SR2;
    volatile uint32_t CCR;
    volatile uint32_t TRISE;
    volatile uint32_t FLTR;
} I2C_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
    volatile uint32_t OR;
} TIM_TypeDef;

static RCC_TypeDef sim_rcc_stub;
static USART_TypeDef sim_usart_stub;
static SPI_TypeDef sim_spi_stub;
static I2C_TypeDef sim_i2c_stub;
static TIM_TypeDef sim_tim_stub;

#define RCC (&sim_rcc_stub)
#define USART1 (&sim_usart_stub)
#define USART2 (&sim_usart_stub)
#define USART6 (&sim_usart_stub)
#define SPI1 (&sim_spi_stub)
#define SPI2 (&sim_spi_stub)
#define SPI3 (&sim_spi_stub)
#define I2C1 (&sim_i2c_stub)
#define I2C2 (&sim_i2c_stub)
#define I2C3 (&sim_i2c_stub)
#define TIM1 (&sim_tim_stub)
#define TIM2 (&sim_tim_stub)
#define TIM3 (&sim_tim_stub)
#define TIM4 (&sim_tim_stub)
#define TIM5 (&sim_tim_stub)
#define __IO volatile

typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_Stub_TypeDef;

static GPIO_Stub_TypeDef sim_gpio_a, sim_gpio_b, sim_gpio_c, sim_gpio_d, sim_gpio_e, sim_gpio_h;

#define GPIOA ((GPIO_TypeDef*)&sim_gpio_a)
#define GPIOB ((GPIO_TypeDef*)&sim_gpio_b)
#define GPIOC ((GPIO_TypeDef*)&sim_gpio_c)
#define GPIOD ((GPIO_TypeDef*)&sim_gpio_d)
#define GPIOE ((GPIO_TypeDef*)&sim_gpio_e)
#define GPIOH ((GPIO_TypeDef*)&sim_gpio_h)

#ifndef OSR_2048
#define OSR_2048 0
#endif