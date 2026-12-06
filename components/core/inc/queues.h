/**
 * @file    queues.h
 * @author  Merlin Kooshmanian
 * @brief   Header file defining queues
 *
 * @copyright Copyright (c) TOLOSAT 2026
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @defgroup kernel Kernel
 * @{
 * @defgroup core Core
 * @{
 * @defgroup queues Queues
 * @brief Queues handling interface.
 * @{
 */

#ifndef QUEUES_H
#define QUEUES_H

/******************************* Include Files *******************************/

#include "kernel_autoconf.h"
#include "kernel_types.h"
#include "core/tasks.h"
#include "core/os.h"

/***************************** Macros Definitions ****************************/

/**
 * @def     QUEUE_CONF(queue_no)
 * @brief   Get queue conf from g_queues_conf_table
 */
#define QUEUE_CONF(queue_no) (g_queues_conf_table[(queue_no) - 1u])

/**
 * @def     QUEUE_DESC(queue_no)
 * @brief   Get queue conf from g_queues_desc_table
 */
#define QUEUE_DESC(queue_no) (g_queues_desc_table[(queue_no) - 1u])

/**
 * @def     IS_A_VALID_QUEUE(queue_no)
 * @brief   Indicates if the queue_no is valid
 */
#define IS_A_VALID_QUEUE(queue_no) \
    (((queue_no) != (queueNo_t)NO_QUEUE) && ((queue_no) < (queueNo_t)CONFIG_MAX_NB_QUEUES) && (QUEUE_DESC(queue_no).status == DESC_USED))

/***************************** Types Definitions *****************************/

/** @brief Queue Handle type */
typedef QueueHandle_t queueHandle_t;

/** @brief Queue entity type */
typedef StaticQueue_t queueQueue_t;

/** @brief Queue data type */
typedef uint8_t queueArray_t;

/**
 * @struct  queueDesc_t
 * @brief   Struct type of a queue dynamic parameters
 */
typedef struct
{
    descStatus_t status;  /**< @brief Indicates if the descriptor is free or used */
    queueHandle_t handle; /**< @brief Queue handle */
    uint32_t nb_msg;      /**< @brief Current number of messages in queue */
} queueDesc_t;

/*************************** Variables Declarations **************************/

/**
 * @var     g_queues_conf_table
 * @brief   Table where all queues' configuration are stored
 */
extern const queueConf_t g_queues_conf_table[CONFIG_MAX_NB_QUEUES];

/**
 * @var     g_queues_desc_table
 * @brief   Table where all queues' descriptors are stored
 */
extern queueDesc_t g_queues_desc_table[CONFIG_MAX_NB_QUEUES];

/*************************** Functions Declarations **************************/

/**
 * @fn      CreateQueues(void)
 * @brief   Function that creates queues
 * @return  Nothing
 */
extern void CreateQueues(void);

/**
 * @fn          QueueWrite(queueNo_t queue, data_t data, length_t length)
 * @brief       Function that send a message in a queue
 * @param[in]   queue   Reference of the queue (as #define in queues_conf.h)
 * @param[in]   data    Message that will be written in the queue
 * @param[in]   length  Size of the message that will be written in the queue
 * @retval      #RET_SUCCESSFUL if writing in the queue is successful
 * @retval      #RET_INVALID_PARAM if queue does not exist or the current task is not the sender
 *
 * This function does not support waits.
 */
extern returnCode_t QueueWrite(queueNo_t queue, data_t data, length_t length);

/**
 * @fn          QueueRead(queueNo_t queue, data_t data, length_t length)
 * @brief       Function that read a message in a queue
 * @param[in]   queue   Reference of the queue (as #define in queues_conf.h)
 * @param[out]  data    Message that will be read in the queue
 * @param[in]   length  Size of the message that will be read in the queue
 * @retval      #RET_SUCCESSFUL if reading in the queue is successful
 * @retval      #RET_INVALID_PARAM if queue does not exist or the current task is not the receiver
 * @retval      #RET_NOT_AVAILABLE if there is no message in the queue currently
 *
 * This function does not support waits.
 */
extern returnCode_t QueueRead(queueNo_t queue, data_t data, length_t length);

/**
 * @fn              QueueIoctl(queueNo_t queue, uint32_t cmd, void *data, uint32_t data_size)
 * @brief           Function that allows specific control over the queue
 * @param[in]       queue       Queue numero
 * @param[in]       cmd         IO control command
 * @param[in,out]   data        Data related to the command (if any), can be input or output
 * @param[in]       data_size   Data length (if any)
 * @retval          #RET_INVALID_PARAM if queue is not valid
 * @retval          #RET_SUCCESSFUL else
 */
extern returnCode_t QueueIoctl(queueNo_t queue, uint32_t cmd, void *data, uint32_t data_size);

#endif /* QUEUES_H */

/**
 * @}
 * @}
 * @}
 */