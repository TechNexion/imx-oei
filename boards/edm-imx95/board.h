/*
 * Copyright 2023-2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BOARD_H
#define BOARD_H

#include "fsl_common.h"
#include "pin_mux.h"
#include "config_board.h"

/*!
 * @addtogroup BRD_OEI_EDM_IMX95
 * @{
 *
 * @file
 * @brief
 *
 * Header file containing the board API.
 */

/*******************************************************************************
 * Types
 ******************************************************************************/

/*!
 * Debug UART configuration info
 */
typedef struct
{
    LPUART_Type *const base;  /*!< LPUART base pointer */
    uint32_t clockId;         /*!< Clock ID */
    uint32_t baud;            /*!< Baud rate */
    uint8_t inst;             /*!< Instance number */
} board_uart_config_t;


/*******************************************************************************
 * BOARD_ID1   BOARD_ID0
 ******************************************************************************/
enum {
	LPDDR5_1GB = 0x01,
	LPDDR5_2GB = 0x02,
	LPDDR5_4GB = 0x03,
	LPDDR5_8GB = 0x04,
	LPDDR5_16GB = 0x05,
	LPDDR5_32GB = 0x06,

	LPDDR4X_1GB = 0x11,
	LPDDR4X_2GB = 0x12,
	LPDDR4X_4GB = 0x13,
	LPDDR4X_8GB = 0x14,
	LPDDR4X_16GB = 0x15,

	DDR_UNKNOWN = 0xffffffff,
};

#define OCRAM_NON_SECURE_BASE_ADDR 0x0204C0000

#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */

/*******************************************************************************
 * API
 ******************************************************************************/

/*! Init hardware */
void BOARD_InitHardware(void);

/*! Init clocks */
void BOARD_InitClocks(void);

/*!
 * Get a device clock debug UART info.
 *
 * This function returns the UART info for the UART used for SM
 * debug.
 *
 * @return Returns the debug UART config info.
 */
const board_uart_config_t *BOARD_GetDebugUart(void);

/*! Init the debug UART */
void BOARD_InitDebugConsole(void);

#if defined(__cplusplus)
}
#endif /* __cplusplus */

/** @} */

#endif /* BOARD_H */
