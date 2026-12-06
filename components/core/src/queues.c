/**
 * @file    queues.c
 * @author  Merlin Kooshmanian
 * @brief   Source file defining queues
 *
 * @copyright Copyright (c) TOLOSAT 2026
 * SPDX-License-Identifier: Apache-2.0
 */

/******************************* Include Files *******************************/

#include "queues.h"
#include "core/tasks.h"
#include "fdir/fdir.h"

/***************************** Macros Definitions ****************************/

/*************************** Functions Declarations **************************/

static returnCode_t GetQueueCount(queueNo_t queue, length_t *count);

/*************************** Variables Definitions ***************************/

/**
 * @copydoc g_queues_desc_table
 */
queueDesc_t g_queues_desc_table[CONFIG_MAX_NB_QUEUES] = { 0 };

/*************************** Functions Definitions ***************************/

/**
 * @copydoc CreateQueues
 */
void CreateQueues(void)
{
    queueNo_t queue = 1u;

    // Create every queue
    while (QUEUE_CONF(queue).queue != NO_QUEUE)
    {
        QUEUE_DESC(queue).handle = xQueueCreate(QUEUE_CONF(queue).max_nb,    // Queue depth
                                                QUEUE_CONF(queue).max_size); // Queue size
        if (QUEUE_DESC(queue).handle == NULL)
        {
            KernelPanic();
        }

        // Indicates the queue is initialised
        QUEUE_DESC(queue).status = DESC_USED;
        queue++;
    }
}

/**
 * @copydoc QueueWrite
 */
returnCode_t QueueWrite(queueNo_t queue, data_t data, length_t length)
{
    returnCode_t return_value = RET_SUCCESSFUL;

    // Check parameter(s)
    if ((IS_A_VALID_QUEUE(queue)) && (data != NULL) && (length != 0u))
    {
        taskNo_t current_task = GetCurrentTask();
        if (current_task != NO_TASK)
        {
            if ((length > QUEUE_CONF(queue).max_size) || (QUEUE_CONF(queue).sender == current_task) || (QUEUE_CONF(queue).sender == ALL_TASKS))
            {
                BaseType_t test_value = xQueueSendToBack(QUEUE_DESC(queue).handle, data, 0u);
                if (test_value == pdTRUE)
                {
                    QUEUE_DESC(queue).nb_msg++;
                }
                else
                {
                    return_value = RET_NOT_AVAILABLE;
                }
            }
            else
            {
                return_value = RET_INVALID_PARAM;
            }
        }
        else
        {
            KernelPanic();
        }
    }
    else
    {
        return_value = RET_INVALID_PARAM;
    }

    return return_value;
}

/**
 * @copydoc QueueRead
 */
returnCode_t QueueRead(queueNo_t queue, data_t data, length_t length)
{
    returnCode_t return_value = RET_SUCCESSFUL;

    // Check parameter(s)
    if ((IS_A_VALID_QUEUE(queue)) && (data != NULL) && (length != 0u))
    {
        taskNo_t current_task = GetCurrentTask();
        if (current_task != NO_TASK)
        {
            if ((length > QUEUE_CONF(queue).max_size) || (QUEUE_CONF(queue).receiver == current_task) || (QUEUE_CONF(queue).receiver == ALL_TASKS))
            {
                BaseType_t test_value = xQueueReceive(QUEUE_DESC(queue).handle, data, 0);
                if (test_value == pdTRUE)
                {
                    QUEUE_DESC(queue).nb_msg--;
                }
                else
                {
                    return_value = RET_NOT_AVAILABLE;
                }
            }
            else
            {
                return_value = RET_INVALID_PARAM;
            }
        }
        else
        {
            KernelPanic();
        }
    }
    else
    {
        return_value = RET_INVALID_PARAM;
    }

    return return_value;
}

/**
 * @copydoc QueueIoctl
 */
returnCode_t QueueIoctl(queueNo_t queue, uint32_t cmd, void *data, uint32_t data_size)
{
    returnCode_t return_value = RET_SUCCESSFUL;

    // Check parameter(s)
    if (IS_A_VALID_QUEUE(queue))
    {
        switch (cmd)
        {
            case IOCTL_QUEUE_GET_COUNT :
                if (data_size == sizeof(length_t))
                {
                    return_value = GetQueueCount(queue, data);
                }
                else
                {
                    return_value = RET_INVALID_PARAM;
                }
                break;
            case IOCTL_QUEUE_GET_RECEIVER :
                if (data_size == sizeof(taskNo_t))
                {
                    taskNo_t *receiver = (taskNo_t *)data;
                    *receiver          = QUEUE_CONF(queue).receiver;
                }
                else
                {
                    return_value = RET_INVALID_PARAM;
                }
                break;
            case IOCTL_QUEUE_GET_SENDER :
                if (data_size == sizeof(taskNo_t))
                {
                    taskNo_t *sender = (taskNo_t *)data;
                    *sender          = QUEUE_CONF(queue).sender;
                }
                else
                {
                    return_value = RET_INVALID_PARAM;
                }
                break;
            default :
                return_value = RET_INVALID_PARAM;
                break;
        }
    }

    return return_value;
}

/**
 * @fn          GetQueueCount(queueNo_t queue, length_t *count)
 * @brief       Function that read how many messages there is in a queue
 * @param[in]   queue   Reference of the queue (as #define in queues_conf.h)
 * @param[out]  count   How many message there is in the queue
 * @retval      #RET_SUCCESSFUL if reading queue capacity is successful
 * @retval      #RET_INVALID_PARAM if queue does not exist or the current task is not the receiver
 */
static returnCode_t GetQueueCount(queueNo_t queue, length_t *count)
{
    returnCode_t return_value = RET_SUCCESSFUL;

    // Check parameter(s)
    if ((IS_A_VALID_QUEUE(queue)) && (count != NULL))
    {
        taskNo_t current_task = GetCurrentTask();
        if (current_task != NO_TASK)
        {
            if ((QUEUE_CONF(queue).receiver == current_task) || (QUEUE_CONF(queue).receiver == ALL_TASKS))
            {
                *count = uxQueueMessagesWaiting(QUEUE_DESC(queue).handle);
            }
            else
            {
                return_value = RET_INVALID_PARAM;
            }
        }
        else
        {
            KernelPanic();
        }
    }
    else
    {
        return_value = RET_INVALID_PARAM;
    }

    return return_value;
}