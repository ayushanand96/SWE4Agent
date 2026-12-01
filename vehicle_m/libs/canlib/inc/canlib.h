/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef CANLIB_H
#define CANLIB_H

#include <stdint.h>
#include <stdlib.h>
#include <linux/can.h>

/**
 * Constant definition
 */
#define CANLIB_SUCCESS (0)
#define CANLIB_FAILURE (-1)

#define CANLIB_NORMAL_SEND      (0)
#define CANLIB_MULTIPLEXOR_SEND (1)

/**
 * CanLibrary Interface
 */
#ifdef __cplusplus
extern "C" {
#endif
void* canlib_createInterface(void (*callback)(struct canfd_frame *data, uint8_t num));
int canlib_destroyInterface(void *userdata);
int canlib_write(void *userdata, int type, struct canfd_frame *candata, uint8_t num);
#ifdef __cplusplus
}
#endif
#endif /* CANLIB_H */
