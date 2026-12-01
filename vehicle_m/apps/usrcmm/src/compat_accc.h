/*
 * compat_accc.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_COMPAT_ACCC
#define H_COMPAT_ACCC

/**
 * include
 */
#include "emulate_accc.h"

/**
 * macro
 */
/**
 * @brief Use ACCC as is.
 */
//#define USE_ACCC_AS_IS

/**
 * function
 */
/**
 * @fn int accc_open( const char * pathname, int flags )
 * @brief  open operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pathname[in] : Path.
 * @param  flags[in] : Flags.
 * @return File descriptor.
 */
#ifdef USE_ACCC_AS_IS
#ifdef LINUX_TEST
#define accc_open(a, b) file_open((a), (b) | O_CREAT, 0777)
#else /* LINUX_TEST */
#define accc_open(a, b) file_open_lite((a), (b))
#endif /* LINUX_TEST */
#else /* USE_ACCC_AS_IS */
#define accc_open(a, b) emulate_accc_open((a), (b))
#endif /* USE_ACCC_AS_IS */

/**
 * @fn int accc_close( int fd )
 * @brief  close operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
#ifdef USE_ACCC_AS_IS
#define accc_close(a) file_close((a))
#else /* USE_ACCC_AS_IS */
#define accc_close(a) emulate_accc_close((a))
#endif /* USE_ACCC_AS_IS */

/**
 * @fn ssize_t accc_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
#ifdef USE_ACCC_AS_IS
#define accc_read_safe(a, b, c, d, e) file_read_safe((a), (b), (c), (d), (e))
#else /* USE_ACCC_AS_IS */
#define accc_read_safe(a, b, c, d, e) emulate_accc_read_safe((a), (b), (c), (d), (e))
#endif /* USE_ACCC_AS_IS */

/**
 * @fn ssize_t accc_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
#ifdef USE_ACCC_AS_IS
#define accc_write_safe(a, b, c, d, e) file_write_safe((a), (b), (c), (d), (e))
#else /* USE_ACCC_AS_IS */
#define accc_write_safe(a, b, c, d, e) emulate_accc_write_safe((a), (b), (c), (d), (e))
#endif /* USE_ACCC_AS_IS */

#endif /* H_COMPAT_ACCC */
/**
 * END OF FILE
 */
