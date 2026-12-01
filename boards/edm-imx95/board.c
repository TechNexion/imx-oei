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

#define IMX95_FSB_FUSE17_ADDR   (0x57518044U)
static uint8_t _get_cpu_type(void)
{
    uint32_t fuse17 = *(volatile uint32_t *)IMX95_FSB_FUSE17_ADDR;
    uint32_t part_num = (fuse17 >> 4U) & 0xFFU;   /* bitIdx=548, width=8 */
    uint32_t pkg_type = (part_num >> 6U) & 0x03U; /* DEV_SM_PN_PKG */

    return pkg_type == 1 ? CPU_15X15_VT :
           pkg_type == 2 ? CPU_19X19_VY :
           pkg_type == 3 ? CPU_19X19_VZ :
           CPU_UNKNOWN;
}

static const char* _cpu_id_to_str(uint8_t cpu_id) {
	return cpu_id == CPU_15X15_VT ? "CPU15(VT)" :
	       cpu_id == CPU_19X19_VY ? "CPU19(VY)" :
		   cpu_id == CPU_19X19_VZ ? "CPU19(VZ)" :
		   "CPU UNKNOW";
}

uint32_t _set_crc_bit(uint32_t value) {
    uint32_t payload = value & 0x7FFFFFFFU;
    uint32_t crc = 1U;

    for (uint32_t bit = 0U; bit < 31U; bit++) {
        crc ^= (payload >> bit) & 1U;
    }
    return payload | (crc << 31U);
}

bool _verify_crc_bit(uint32_t value) {
    if (value == 0) {
        return false;
    }
    uint32_t expected = _set_crc_bit(value);
    return (value & 0x80000000U) == (expected & 0x80000000U);
}


static void _set_ddr_global_data(uint32_t board_id, uint8_t ddr_id, uint8_t cpu_type) {
    uint32_t val = ((cpu_type&0x03) << 16) | ((board_id&0x00FF) << 8) | (ddr_id & 0xFF);

    val = _set_crc_bit(val);

    Write32(OCRAM_NON_SECURE_BASE_ADDR, val);
}

#ifdef SUPPORT_MULTI_DDR
static void _memcpy(void *dest, const void *src, size_t n) {
    char *d = (char *)dest;
    const char *s = (const char *)src;

    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

static void _copy_data(void) {
    if (&__data_start__[0] != &__data_load_start__[0]) {
        _memcpy(__data_start__, __data_load_start__, (size_t) __data_size__);
    }
}
#endif /* SUPPORT_MULTI_DDR */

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
static uint16_t _get_ddr_type(uint8_t board_id, uint8_t ddrcode) {
#if (defined (SUPPORT_MULTI_DDR) && defined (BOARD_ID_SUPPORT) )
    uint32_t ret = DDR_UNKNOWN;
    switch (board_id) {
        case BOARD_ID_MESOS_V1300:
            ret = ddrcode + LPDDR4X_CPU15_1GB;
            break;
        case BOARD_ID_MESOS_V1600:
            ret = ddrcode + LPDDR4X_CPU19_1GB;
            break;
        default:
            ret = DDR_UNKNOWN;
            break;
    }
    return ret;
#elif defined (LPDDR4X_MULTI)
    return (ddrcode == 0) ? DDR_UNKNOWN : ((ddrcode - 1) + LPDDR4X_CPU19_2GB);
#elif defined (LPDDR5_MULTI)
    return (ddrcode == 0) ? DDR_UNKNOWN : ((ddrcode - 1) + LPDDR5_CPU19_4GB);
#else
    return DDR_UNKNOWN;
#endif /* SUPPORT_MULTI_DDR */
}


static const char* _get_ddr_type_str(uint32_t ddr_id) {
    uint32_t val = ddr_id & 0x00f0;

    return (ddr_id == DDR_UNKNOWN) ? "UNKNOWN TYPE" :
           (val == 0x00) ? "LPDDR5" :
           (val == 0x10) ? "LPDDR4X" :
           (val == 0x20) ? "LPDDR4X" :
           "UNKNOWN TYPE";
}


static uint8_t _get_ddr_size(uint32_t ddr_id) {
    uint32_t val = ddr_id & 0x000f;
    return (val == 0) ? 0 : 1 << (val - 1);
}

static uint8_t _get_gpio_val(uint8_t gpio_idx) {
    /* Initialize GPIOs for DRAM detection */
    rgpio_pin_config_t gpioConfig = {
        kRGPIO_DigitalInput,
        0U
    };
    RGPIO_PinInit(GPIO1, gpio_idx, &gpioConfig);
    return RGPIO_ReadPinInput(GPIO1, gpio_idx);
}


static const char* _get_board_name(uint8_t id) {
#if defined(BOARD_ID_SUPPORT)
    switch (id) {
        case BOARD_ID_MESOS_V1600:return "MESOS_V1600";
        case BOARD_ID_MESOS_V1300:return "MESOS_V1300";
        case BOARD_ID_TELOS_1700: return "TELOS_V1700";
        default:                  return "Not support BOARD";
    }
#else
    // Based on the current situation, only the EDM imx95 does not support Board ID.
    #if defined (IMX95_EDM)  && defined (LPDDR4X_MULTI)
        return "EDM-IMX95-R";
    #elif defined (IMX95_EDM)  && defined (LPDDR5_MULTI)
        return "EDM-IMX95";
    #else
        return "Not support BOARD";
    #endif
#endif
}

static uint8_t _get_board_id(uint8_t id) {
#if defined(BOARD_ID_SUPPORT)
    // For MESOS board REV01
    return id == 0 ? BOARD_ID_MESOS_V1600 : BOARD_ID_MESOS_V1300;
#else
    return BOARD_ID_NOT_SUPPORT;
#endif
}

static void BOARD_DetectDDR(void) {
    // TODO: Inplemnt BOARD id, gpio 12:2:3
    uint8_t board_id = _get_board_id(_get_gpio_val(3));
    uint8_t ddr_code = _get_gpio_val(9) << 1 | _get_gpio_val(8);
    uint32_t ddr_id  = _get_ddr_type(board_id, ddr_code);
    uint8_t ddr_size = _get_ddr_size(ddr_id);
    uint8_t cpu_type = _get_cpu_type();

    printf("BOARD Name: %s(0x%x)\n", _get_board_name(board_id), board_id);
    if (ddr_id == DDR_UNKNOWN) {
        printf("DDR Type: UNKNOWN TYPE(0x%x)\n", ddr_code);
    } else {
        printf("DDR Type: %s_%dGB\n", _get_ddr_type_str(ddr_id), ddr_size);
    }
	printf("CPU Type: %s\n", _cpu_id_to_str(cpu_type));

#ifdef DDR_CONFIG_STR
    printf("Build-time DDR Config: %s\n", DDR_CONFIG_STR);
#endif
    _set_ddr_global_data(board_id, ddr_id, cpu_type);
}

/*--------------------------------------------------------------------------*/
/* Initialize board                                                         */
/*--------------------------------------------------------------------------*/
void BOARD_InitHardware(void) {

#ifdef SUPPORT_MULTI_DDR
    _copy_data();
#endif

    Clock_Init();

#if defined(DEBUG)
    BOARD_InitPins();
    BOARD_InitDebugConsole();
#endif

    BOARD_DetectDDR();
#ifdef SUPPORT_MULTI_DDR
    ddr_conf_init();
#endif

}
