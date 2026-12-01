/*
 * file_api.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_FILE_API
#define H_FILE_API
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * include
 */
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/time.h>
//#include <time.h>
#include <sys/ioctl.h>
#include <linux/fs.h>
#include <sys/poll.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <termios.h>
#include <linux/input.h>
/* -- Header for file access, please append here -- */

/**
 * function
 */
/**
 * @fn void register_file_access_debug_target( const char * file_path )
 * @brief  Register the file access debugged.
 * @date   2015.11.17
 * @author Kenji Masuda
 * @param  file_path[in] : File path.
 * @return -
 */
void register_file_access_debug_target( const char * file_path );

/**
 * @fn int file_socket_server( const char * domain_name, int backlog )
 * @brief  Please refer to the specification of POSIX of "socket,listen,bind".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "socket,listen,bind".
 * @return Please refer to the specification of POSIX of "socket,listen,bind".
 */
int file_socket_server( const char * domain_name, int backlog );

/**
 * @fn int file_socket_client( const char * domain_name )
 * @brief  Please refer to the specification of POSIX of "socket,connect".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "socket,connect".
 * @return Please refer to the specification of POSIX of "socket,connect".
 */
int file_socket_client( const char * domain_name );

/**
 * @fn int file_socket( int domain, int type, int protocol )
 * @brief  Please refer to the specification of POSIX of "socket".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "socket".
 * @return Please refer to the specification of POSIX of "socket".
 */
int file_socket( int domain, int type, int protocol );

/**
 * @fn int file_listen( int sockfd, int backlog )
 * @brief  Please refer to the specification of POSIX of "listen".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "listen".
 * @return Please refer to the specification of POSIX of "listen".
 */
int file_listen( int sockfd, int backlog );

/**
 * @fn int file_bind( int sockfd, const struct sockaddr * addr, socklen_t addrlen )
 * @brief  Please refer to the specification of POSIX of "bind".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "bind".
 * @return Please refer to the specification of POSIX of "bind".
 */
int file_bind( int sockfd, const struct sockaddr * addr, socklen_t addrlen );

/**
 * @fn int file_accept( int sockfd, struct sockaddr * addr, socklen_t * addrlen )
 * @brief  Please refer to the specification of POSIX of "accept".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "accept".
 * @return Please refer to the specification of POSIX of "accept".
 */
int file_accept( int sockfd, struct sockaddr * addr, socklen_t * addrlen );

/**
 * @fn int file_connect( int sockfd, const struct sockaddr * addr, socklen_t addrlen )
 * @brief  Please refer to the specification of POSIX of "connect".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "connect".
 * @return Please refer to the specification of POSIX of "connect".
 */
int file_connect( int sockfd, const struct sockaddr * addr, socklen_t addrlen );

/**
 * @fn int file_select( int nfds, fd_set * readfds, fd_set * writefds, fd_set * exceptfds, struct timeval * timeout )
 * @brief  Please refer to the specification of POSIX of "select".
 * @date   2015.04.22
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "select".
 * @return Please refer to the specification of POSIX of "select".
 */
int file_select( int nfds, fd_set * readfds, fd_set * writefds, fd_set * exceptfds, struct timeval * timeout );

/**
 * @fn ssize_t file_recvfrom( int sockfd, void * buf, size_t len, int flags, struct sockaddr * src_addr, socklen_t * addrlen )
 * @brief  Please refer to the specification of POSIX of "recvfrom".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "recvfrom".
 * @return Please refer to the specification of POSIX of "recvfrom".
 */
ssize_t file_recvfrom( int sockfd, void * buf, size_t len, int flags, struct sockaddr * src_addr, socklen_t * addrlen );

/**
 * @fn ssize_t file_sendto( int sockfd, const void * buf, size_t len, int flags, const struct sockaddr * dest_addr, socklen_t addrlen )
 * @brief  Please refer to the specification of POSIX of "sendto".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "sendto".
 * @return Please refer to the specification of POSIX of "sendto".
 */
ssize_t file_sendto( int sockfd, const void * buf, size_t len, int flags, const struct sockaddr * dest_addr, socklen_t addrlen );

/**
 * @fn int file_open( const char * pathname, int flags, mode_t mode )
 * @brief  Please refer to the specification of POSIX of "open".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "open".
 * @return Please refer to the specification of POSIX of "open".
 */
/*-------------------------------------*/
int file_open( const char * pathname, int flags, mode_t mode );
/*-------------------------------------*/
#define file_open_lite( _pathname, _flags ) file_open((_pathname), (_flags), 0)
/*-------------------------------------*/

/**
 * @fn int file_close( int fd )
 * @brief  Please refer to the specification of POSIX of "close".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "close".
 * @return Please refer to the specification of POSIX of "close".
 */
int file_close( int fd );

/**
 * @fn ssize_t file_read( int fd, void * buf, size_t count )
 * @brief  Please refer to the specification of POSIX of "read".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "read".
 * @return Please refer to the specification of POSIX of "read".
 */
ssize_t file_read( int fd, void * buf, size_t count );

/**
 * @fn ssize_t file_write( int fd, void * buf, size_t count )
 * @brief  Please refer to the specification of POSIX of "write".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "write".
 * @return Please refer to the specification of POSIX of "write".
 */
ssize_t file_write( int fd, void * buf, size_t count );

/**
 * @fn ssize_t file_read_or_write_safe( int fd, char * buf, size_t size, int is_read, unsigned long retry, useconds_t usec )
 * @brief  Please refer to the specification of POSIX of "read,write".
 * @date   2012.01.22
 * @author Kenji Masuda
 * @param  fd[in] : Please refer to the specification of POSIX of "read,write".
 * @param  buf[out] : Please refer to the specification of POSIX of "read,write".
 * @param  size[in] : Please refer to the specification of POSIX of "read,write".
 * @param  is_read[in] : When reading, it's true.
 * @param  retry[in] : The number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return Please refer to the specification of POSIX of "read,write".
 */
/*-------------------------------------*/
ssize_t file_read_or_write_safe( int fd, char * buf, size_t size, int is_read, unsigned long retry, useconds_t usec );
/*-------------------------------------*/
#define file_read_safe( _fd, _buf, _size, _retry, _usec ) file_read_or_write_safe((_fd), (_buf), (_size), 1, (_retry), (_usec))
#define file_write_safe( _fd, _buf, _size, _retry, _usec ) file_read_or_write_safe((_fd), (_buf), (_size), 0, (_retry), (_usec))
/*-------------------------------------*/

/**
 * @fn int file_pipe( int pipefd[2] )
 * @brief  Please refer to the specification of POSIX of "pipe".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "pipe".
 * @return Please refer to the specification of POSIX of "pipe".
 */
int file_pipe( int pipefd[2] );

/**
 * @fn int file_tcgetattr( int fd, struct termios * termios_p )
 * @brief  Please refer to the specification of POSIX of "tcgetattr".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "tcgetattr".
 * @return Please refer to the specification of POSIX of "tcgetattr".
 */
int file_tcgetattr( int fd, struct termios * termios_p );

/**
 * @fn int file_tcsetattr( int fd, int optional_actions, const struct termios * termios_p )
 * @brief  Please refer to the specification of POSIX of "tcsetattr".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "tcsetattr".
 * @return Please refer to the specification of POSIX of "tcsetattr".
 */
int file_tcsetattr( int fd, int optional_actions, const struct termios * termios_p );

/**
 * @fn int file_tcflush( int fd, int queue_selector )
 * @brief  Please refer to the specification of POSIX of "tcflush".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "tcflush".
 * @return Please refer to the specification of POSIX of "tcflush".
 */
int file_tcflush( int fd, int queue_selector );

/**
 * @fn int file_send_input_event( char * device_name, int code, int value )
 * @brief  Key events I will raise.
 * @date   2015/05/18
 * @author Kenji Masuda
 * @param  device_name[in] : Key events device name.
 * @param  code[in] : Key code.
 * @param  value[in] : Key value.
 * @return  0 : success
 * @return -1 : error
 */
int file_send_input_event( char * device_name, int code, int value );

/**
 * @fn void bootkpi_marker_entry( const char * marker_entry_name )
 * @brief  Add a marker for bootkpi.
 * @date   2015.11.05
 * @author Kenji Masuda
 * @param  marker_entry_name[in] : Marker entry name.
 * @return -
 */
void bootkpi_marker_entry( const char * marker_entry_name );

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* H_FILE_API */
/**
 * END OF FILE
 */
