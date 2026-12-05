#ifndef CORE_STATUS_H
#define CORE_STATUS_H

typedef enum {
    BSP_OK = 0,
    BSP_ERR_PARAM,
    BSP_ERR_TIMEOUT,
    BSP_ERR_BUSY,
    BSP_ERR_NACK,
    BSP_ERR_CRC,
    BSP_ERR_IO,
    BSP_ERR_UNSUPPORTED,
} bsp_status_t;

#endif /* CORE_STATUS_H */
