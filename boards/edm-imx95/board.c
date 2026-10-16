/*
 * Copyright 2023-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include "clock.h"
#include "oei.h"
#include "board.h"
#include "fsl_lpuart.h"
#include "fsl_ccm.h"
#include "fsl_clock.h"
#include "fsl_rgpio.h"

#ifdef SUPPORT_MULTI_DDR
extern char __data_start__ [];
extern char __data_size__ [];
extern char __data_load_start__ [];
void ddr_conf_init(void);
#endif

#if defined(DEBUG)
/*******************************************************************************
 * Variables
 ******************************************************************************/
/* Debug UART base pointer list */
static LPUART_Type *const s_uartBases[] = LPUART_BASE_PTRS;

/* Debug UART clock list */
static uint32_t const s_uartClks[] =
{
    0U,
    CLOCK_ROOT_LPUART1,
    CLOCK_ROOT_LPUART2,
    CLOCK_ROOT_LPUART3,
    CLOCK_ROOT_LPUART4,
    CLOCK_ROOT_LPUART5,
    CLOCK_ROOT_LPUART6,
    CLOCK_ROOT_LPUART7,
    CLOCK_ROOT_LPUART8
};

/* Debug UART configuration info */
static board_uart_config_t const s_uartConfig =
{
    .base = s_uartBases[BOARD_DEBUG_UART_INSTANCE],
    .clockId = s_uartClks[BOARD_DEBUG_UART_INSTANCE],
    .baud = BOARD_DEBUG_UART_BAUDRATE,
    .inst = BOARD_DEBUG_UART_INSTANCE
};

/*******************************************************************************
 * Code
 ******************************************************************************/

/*--------------------------------------------------------------------------*/
/* Return the debug UART info                                               */
/*--------------------------------------------------------------------------*/
const board_uart_config_t *BOARD_GetDebugUart(void)
{
    return &s_uartConfig;
}

/*--------------------------------------------------------------------------*/
/* Initialize debug console                                                 */
/*--------------------------------------------------------------------------*/
void BOARD_InitDebugConsole(void)
{
    if (s_uartConfig.base != NULL)
    {
#if 0
        uint64_t rate = CCM_RootGetRate(s_uartConfig.clockId);
#else
        uint64_t rate = 24000000;
#endif

        /* Configure debug UART */
        lpuart_config_t lpuart_config;
        LPUART_GetDefaultConfig(&lpuart_config);
        lpuart_config.baudRate_Bps = s_uartConfig.baud;
        lpuart_config.rxFifoWatermark = ((uint8_t)
            FSL_FEATURE_LPUART_FIFO_SIZEn(s_uartConfig.base)) - 1U;
        lpuart_config.txFifoWatermark = ((uint8_t)
            FSL_FEATURE_LPUART_FIFO_SIZEn(s_uartConfig.base)) - 1U;
        lpuart_config.enableTx = true;
        lpuart_config.enableRx = true;
        (void) LPUART_Init(s_uartConfig.base, &lpuart_config,
            (uint32_t) rate & 0xFFFFFFFFU);
    }
}
#endif /* DEBUG */

#ifdef SUPPORT_MULTI_DDR
static void _memcpy(void *dest, const void *src, size_t n)
{
    char *d = (char *)dest;
    const char *s = (const char *)src;

    for (size_t i = 0; i < n; i++)
    {
        d[i] = s[i];
    }
}

static void _copy_data(void)
{
    if (&__data_start__[0] != &__data_load_start__[0])
    {
        _memcpy(__data_start__, __data_load_start__, (size_t) __data_size__);
    }
}


/* DDR type define,
 *
 * IMX95_MESOS, LPDDR4X
 * 0=1GB,1=2GB, 2=4GB, 3=8GB
 *
 * IMX95_EDM, LPDDR4X
 * 0=Unknown,1=2GB, 2=4GB, 3=8GB
 *
 * IMX95_EDM, LPDDR5
 * 0=Unknown,1=4GB, 2=8GB, 3=16GB
*/
static uint32_t _get_ddr_type(uint8_t ddrcode) {
#if   defined (IMX95_MESOS) && defined (LPDDR4X)
    return ddrcode + LPDDR4X_1GB;
#elif defined (IMX95_EDM)  && defined (LPDDR4X)
    return (ddrcode == 0) ? DDR_UNKNOWN : ((ddrcode - 1) + LPDDR4X_2GB);
#elif defined (IMX95_EDM)  && defined (LPDDR5)
    return (ddrcode == 0) ? DDR_UNKNOWN : ((ddrcode - 1) + LPDDR5_4GB);
#else
    #error "Not define BOARD type"
#endif
}

static const char* _get_ddr_type_str(uint32_t ddr_id) {
    uint32_t val = ddr_id & 0x00f0;
    return (ddr_id == DDR_UNKNOWN) ? "UNKNOWN TYPE" :
           (val == 0x00) ? "LPDDR5" :
           (val == 0x10) ? "LPDDR4X" :
           "UNKNOWN TYPE";
}

static uint8_t _get_ddr_size(uint32_t ddr_id) {
    uint32_t val = ddr_id & 0x000f;
    return (val == 0) ? 0 : 1 << (val - 1);
}

static void BOARD_DetectDDR(void)
{
    /* Initialize GPIOs for DRAM detection */
    rgpio_pin_config_t gpioConfig = {
        kRGPIO_DigitalInput,
        0U
    };

    RGPIO_PinInit(GPIO1, 8U, &gpioConfig);
    RGPIO_PinInit(GPIO1, 9U, &gpioConfig);
    uint8_t ddrcode = (RGPIO_ReadPinInput(GPIO1, 9U) << 1) |
                       RGPIO_ReadPinInput(GPIO1, 8U);
    uint32_t ddr_id = _get_ddr_type(ddrcode);
    const char* ddr_type_str = _get_ddr_type_str(ddr_id);
    uint8_t ddr_size = _get_ddr_size(ddr_id);

    if (ddr_id == DDR_UNKNOWN) {
        printf("DDR Type: UNKNOWN %x TYPE\n", ddrcode);
    } else {
        printf("DDR Type: %s_%dGB\n", ddr_type_str, ddr_size);
    }

#ifdef DDR_CONFIG_STR
    printf("Build-time DDR Config: %s\n", DDR_CONFIG_STR);
#endif
    Write32(OCRAM_NON_SECURE_BASE_ADDR, ddr_id);
}
#endif
/*--------------------------------------------------------------------------*/
/* Initialize board                                                         */
/*--------------------------------------------------------------------------*/
void BOARD_InitHardware(void)
{

#ifdef SUPPORT_MULTI_DDR
    _copy_data();
#endif

    Clock_Init();

#if defined(DEBUG)
    BOARD_InitPins();
    BOARD_InitDebugConsole();
#endif

#ifdef SUPPORT_MULTI_DDR
    BOARD_DetectDDR();
    ddr_conf_init();
#endif

}
