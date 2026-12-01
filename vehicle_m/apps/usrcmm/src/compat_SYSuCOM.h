/*
 * compat_SYSuCOM.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_COMPAT_SYSUCOM
#define H_COMPAT_SYSUCOM

/**
 * include
 */
#include "emulate_SYSuCOM.h"

/**
 * macro
 */
/**
 * @brief Use SYSuCOM as is.
 */
//#define USE_SYSUCOM_AS_IS

/**
 * function
 */
/**
 * @fn int SYSuCOM_open( const char * pathname, int flags )
 * @brief  open operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pathname[in] : Path.
 * @param  flags[in] : Flags.
 * @return File descriptor.
 */
#ifdef USE_SYSUCOM_AS_IS
#ifdef LINUX_TEST
#define SYSuCOM_open(a, b) file_open((a), (b) | O_CREAT, 0777)
#else /* LINUX_TEST */
#define SYSuCOM_open(a, b) file_open_lite((a), (b))
#endif /* LINUX_TEST */
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_open(a, b) emulate_SYSuCOM_open((a), (b))
#endif /* USE_SYSUCOM_AS_IS */

/**
 * @fn int SYSuCOM_close( int fd )
 * @brief  close operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
#ifdef USE_SYSUCOM_AS_IS
#define SYSuCOM_close(a) file_close((a))
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_close(a) emulate_SYSuCOM_close((a))
#endif /* USE_SYSUCOM_AS_IS */

/**
 * @fn ssize_t SYSuCOM_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
#ifdef USE_SYSUCOM_AS_IS
#define SYSuCOM_read_safe(a, b, c, d, e) file_read_safe((a), (b), (c), (d), (e))
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_read_safe(a, b, c, d, e) emulate_SYSuCOM_read_safe((a), (b), (c), (d), (e))
#endif /* USE_SYSUCOM_AS_IS */

/**
 * @fn ssize_t SYSuCOM_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
#ifdef USE_SYSUCOM_AS_IS
#define SYSuCOM_write_safe(a, b, c, d, e) file_write_safe((a), (b), (c), (d), (e))
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_write_safe(a, b, c, d, e) emulate_SYSuCOM_write_safe((a), (b), (c), (d), (e))
#endif /* USE_SYSUCOM_AS_IS */

/**
 * @fn int SYSuCOM_ioctl( int fd, unsigned long request, void * request_data )
 * @brief  ioctl operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  request[in] : Request.
 * @param  request_data[in] : Request data.
 * @return It's 0 in case of success.
 */
#ifdef USE_SYSUCOM_AS_IS
#define SYSuCOM_ioctl(a, b, c) ioctl((a), (b), (c))
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_ioctl(a, b, c) emulate_SYSuCOM_ioctl((a), (b), (c))
#endif /* USE_SYSUCOM_AS_IS */

/**
 * @fn int SYSuCOM_tcflush( int fd, unsigned long request )
 * @brief  tcflush operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  queue_selector[in] : Queue selector.
 * @return It's 0 in case of success.
 */
#ifdef USE_SYSUCOM_AS_IS
#define SYSuCOM_tcflush(a, b) file_tcflush((a), (b))
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_tcflush(a, b) emulate_SYSuCOM_tcflush((a), (b))
#endif /* USE_SYSUCOM_AS_IS */

/**
 * @fn int SYSuCOM_send_back( unsigned char ft, size_t dl, unsigned char * df )
 * @brief  Send back SYSuCOM transfer frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  ft[in] : SYSuCOM transfer frame type.
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
#ifdef USE_SYSUCOM_AS_IS
#define SYSuCOM_send_back(a, b, c) (-1)
#else /* USE_SYSUCOM_AS_IS */
#define SYSuCOM_send_back(a, b, c) emulate_SYSuCOM_send_back((a), (b), (c))
#endif /* USE_SYSUCOM_AS_IS */

#endif /* H_COMPAT_SYSUCOM */
/**
 * END OF FILE
 */
