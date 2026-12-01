/* Isolated test ABI stand-in; never used by the production library targets. */
#ifndef CANLIB_TEST_USRCMMLIB_H
#define CANLIB_TEST_USRCMMLIB_H
#include <stdbool.h>
#include <stdint.h>
#ifndef __packed
#define __packed __attribute__((packed))
#endif
typedef void cbFuncType(void *, uint32_t, uint32_t, uint32_t, uint8_t *, uint32_t);
void *UsrCmmStartCan(cbFuncType *callback);
int UsrCmmStop(void *userdata);
int UsrCmmSend(void *userdata, uint32_t category, uint32_t opc,
               uint32_t opcExt, uint8_t *data, uint32_t length);
#endif
