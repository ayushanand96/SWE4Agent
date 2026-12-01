/*
 * emulate_SYSuCOM.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_EMULATE_SYSUCOM
#define H_EMULATE_SYSUCOM

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int emulate_SYSuCOM_open( const char * pathname, int flags )
 * @brief  open operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pathname[in] : Path.
 * @param  flags[in] : Flags.
 * @return File descriptor.
 */
int emulate_SYSuCOM_open( const char * pathname, int flags );

/**
 * @fn int emulate_SYSuCOM_close( int fd )
 * @brief  close operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_close( int fd );

/**
 * @fn ssize_t emulate_SYSuCOM_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
ssize_t emulate_SYSuCOM_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec );

/**
 * @fn ssize_t emulate_SYSuCOM_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
ssize_t emulate_SYSuCOM_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec );

/**
 * @fn int emulate_SYSuCOM_ioctl( int fd, unsigned long request, void * request_data )
 * @brief  ioctl operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  request[in] : Request.
 * @param  request_data[in] : Request data.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_ioctl( int fd, unsigned long request, void * request_data );

/**
 * @fn int emulate_SYSuCOM_tcflush( int fd, unsigned long request )
 * @brief  tcflush operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  queue_selector[in] : Queue selector.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_tcflush( int fd, int queue_selector );

/**
 * @fn int emulate_SYSuCOM_send_back( unsigned char ft, size_t dl, const unsigned char * df )
 * @brief  Send back SYSuCOM transfer frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  ft[in] : SYSuCOM transfer frame type.
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_send_back( unsigned char ft, size_t dl, const unsigned char * df );

#endif /* H_EMULATE_SYSUCOM */
/**
 * END OF FILE
 */
