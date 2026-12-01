/*
 * emulate_accc.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_EMULATE_ACCC
#define H_EMULATE_ACCC

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int emulate_accc_open( const char * pathname, int flags )
 * @brief  open operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pathname[in] : Path.
 * @param  flags[in] : Flags.
 * @return File descriptor.
 */
int emulate_accc_open( const char * pathname, int flags );

/**
 * @fn int emulate_accc_close( int fd )
 * @brief  close operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int emulate_accc_close( int fd );

/**
 * @fn ssize_t emulate_accc_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
 * @brief  read (safe) operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[out] : Read data.
 * @param  size[in] : Read size.
 * @param  retry[in] : The number of retries.
 * @param  usec[in] : Retry interval. (Microsecond)
 * @return Read size.
 */
ssize_t emulate_accc_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec );

/**
 * @fn ssize_t emulate_accc_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
 * @brief  write (safe) operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in] : Write data.
 * @param  size[in] : Write size.
 * @param  retry[in] : The number of retries.
 * @param  usec[in] : Retry interval. (Microsecond)
 * @return Written size.
 */
ssize_t emulate_accc_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec );

#endif /* H_EMULATE_ACCC */
/**
 * END OF FILE
 */
