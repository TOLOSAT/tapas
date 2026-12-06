/**
 * @file    time_conversions.h
 * @author  Matteo Planchet
 * @brief   Header file for time conversions
 *
 * @copyright Copyright (c) TOLOSAT 2026
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @defgroup kernel Kernel
 * @{
 * @defgroup utils Utils
 * @{
 * @defgroup time_conversions Time Conversions
 * @brief Functions for time conversions.
 * @{
 */

#ifndef TIME_CONVERSIONS_H
#define TIME_CONVERSIONS_H

#include "kernel_types.h"

/**
 * @def     CUC_TO_TICK(cuc_time, kernel_freq)
 * @brief   Convert CUC time format to ticks
 *
 * @note    1. Get the T-field from CUC by removing the P-field
 * @note    2. Convert to ms by multiplying by 1000
 * @note    3. Divide by 2^24 to normalize
 * @note    4. The final division by 2^24 truncates (result rounded down)
 * @note    5. Keep 32 bits by masking with 0xffffffff
 */
#define CUC_TO_TICK(cuc_time, kernel_freq) ((tick_t)(((((cuc_time) & (~CUC_P_FIELD_MASK)) * (time_t)(kernel_freq)) / (1ull << 24)) & 0xffffffffull))

/**
 * @def     MS_TO_TICK(ms, kernel_freq)
 * @brief   Convert a duration in milliseconds to ticks
 *
 * @note    1. Multiply by the kernel tick frequency using a 64-bit intermediate to avoid overflow
 * @note    2. Divide by 1000 with truncation (result rounded down, e.g. 5 ms at 100 Hz -> 0 tick)
 */
#define MS_TO_TICK(ms, kernel_freq)        ((tick_t)(((uint64_t)(ms) * (uint64_t)(kernel_freq)) / 1000u))

#endif /* TIME_CONVERSIONS_H */

/**
 * @}
 * @}
 * @}
 */