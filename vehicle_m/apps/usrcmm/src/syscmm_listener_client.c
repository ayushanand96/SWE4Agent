/*
 * syscmm_listener_client.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_LISTENER_CLIENT
#define C_SYSCMM_LISTENER_CLIENT

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
//#include <signal.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/un.h>
#include <cutils/sockets.h>
#include "syscmm_listener_common.h"
#include "syscmm_listener_client.h"

/**
 * macro
 */
/**
 * @brief It is used for choosing the smaller one.
 */
#define MIN(a,b) ((size_t)(((a)>=(b))?(b):(a)))

/**
 * function
 */
/**
 * @fn int parse_code( char * text, char ** p_msg )
 * @brief  A code is taken out.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  text[in] : The character string which has a code in a head.
 * @param  p_msg[out] : The head pointer of a message.
 * @return The taken-out code.
 */
static int parse_code( char * text, char ** p_msg )
{
    int  i      = 0;
    int  code   = 0;
    char tmp[4] = { 0, 0, 0, 0 };

    /****start****/

    /* An argument is checked. */
    if ( text == NULL ) { return 500; }

    /* A code is taken out. */
    for ( i = 0; i < 3 && text[i] != '\0' && text[i] != ' '; i++ ) { tmp[i] = text[i]; }

    /* The head pointer of a message is returned. */
    if ( (p_msg != NULL) && text[i] == ' ' ) { (*p_msg) = &text[i+1]; }

    return atoi(tmp);
}

/**
 * @fn int recv_response( int sock, int (* cb_func)(int code, const char * msg), long timeout_sec )
 * @brief  A response is received.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  sock[in] : File descriptor.
 * @param  cb_func[in] : Callback function.
 * @param  timeout_sec[in] : Time out. (seconds)
 * @return It's 0 in case of success.
 */
static int recv_response( int sock, int (* cb_func)(int code, const char * msg), long timeout_sec )
{
    char   buf[1024];
    char   tmp[1024];
    size_t before_use_size = 0;

    /****start****/

    /* A buffer is made empty. */
    memset(buf, 0, sizeof(buf));
    memset(tmp, 0, sizeof(tmp));

    /* It waits for a response. (LOOP) */
    while (1)
    {   /* A buffer is made empty. */
        int              rc        = 0;
        size_t           size      = 0;
        size_t           i         = 0;
        size_t           offset    = 0;
        struct timeval   timeout   = { .tv_sec = ((time_t) timeout_sec), .tv_usec = ((suseconds_t) 0), };
        struct timeval * p_timeout = ((timeout_sec >= ((long) 0)) ? (&timeout) : NULL);
        fd_set           read_fds;
        FD_ZERO(&read_fds);
        FD_SET(sock, &read_fds);

        /* It waits for a response. */
             if ( (rc = select((sock + 1), &read_fds, NULL, NULL, p_timeout)) < 0 ) { return -1; } /* error    -> The completion of reception. */
        else if ( (rc == 0) )                                                       { return -1; } /* time out -> The completion of reception. */
        else if ( (FD_ISSET(sock, &read_fds)) )
        {   /* A response is received. */
                 if ( ((ssize_t) (size = read(sock, (buf + before_use_size), (((size_t) sizeof(buf)) - before_use_size)))) < 0 ) { return -1; } /* error           -> The completion of reception. */
            else if ( size == ((ssize_t) 0) )                                                                                    { return -1; } /* server shutdown -> The completion of reception. */ /* This is unsigned. */
            else { /* Do nothing. */ }
            size += before_use_size;

            /* A response is read. */
            for ( offset = 0, i = 0; i < size; i++ )
            {   /* One line is acquired. */
                if ( buf[i] == '\0' )
                {   /* The contents of a response are analyzed. */
                    char * head = buf + offset;
                    char * msg  = NULL;
                    int    code = parse_code(head, &msg);

                    /* A reception result is displayed. */
                    if ( cb_func != NULL ) {}
                    else
                    if ( code == RESPONSE_CODE_MESSAGE_DISP ) { printf("%s\n", ((msg != NULL) ? msg : "NONE")); }
                    else { /* Do nothing. */ }

                    /* Reception continuous judging. */
                    if ( cb_func != NULL )
                    {   /* Callback. */
                        if ( !(_Bool)cb_func(code, (const char *) ((msg != NULL) ? msg : "NONE")) ) { return 0; } /* Return value is 0. -> The completion of reception. */
                    }
                    else
                    if ( code >= RESPONSE_CODE_COMMAND_RESULT_START && code < RESPONSE_CODE_NOTIFY_START ) { return 0; } /* success -> The completion of reception. */
                    else { /* Do nothing. */ }
                    offset = i + 1; /* This is unsigned. */
                }
            }

            /* Could it read to the last? */
            if ( offset < size )
            {   /* The imperfect character string remained. */
                before_use_size = size - offset;
                memset(tmp, 0, sizeof(tmp));
                memcpy(tmp, &buf[offset], before_use_size);
                memcpy(buf, tmp, before_use_size);
            }
            else
            {   /* The character string was perfect. */
                before_use_size = 0;
            }
        }
        else { /* Do nothing. */ }
    }
}

/**
 * @fn int send_command( int sock, int argc, char ** argv, int (* cb_func)(int code, const char * msg), long timeout_sec )
 * @brief  A demand is notified.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  sock[in] : File descriptor.
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @param  cb_func[in] : Callback function.
 * @param  timeout_sec[in] : Time out. (seconds)
 * @return It's 0 in case of success.
 */
static int send_command( int sock, int argc, char ** argv, int (* cb_func)(int code, const char * msg), long timeout_sec )
{
    int    i   = 0;
    size_t len = 0;
    char   buf[1024];
    char   tmp[1024];

    /****start****/

    /* An argument is checked. */
    if ( argc <= 0 )
    {   /* error */
        return -1;
    }

    /* A buffer is made empty. */
    memset(buf, 0, sizeof(buf));
    memset(tmp, 0, sizeof(tmp));

    /* The contents which should be demanded are created. */
    for ( i = 0; i < argc; i++ )
    {   /* One argument is added. */
        if ( i == (argc - 1) ) { snprintf(tmp, sizeof(tmp), "%s\"%s\"",  buf, argv[i]); }
        else                   { snprintf(tmp, sizeof(tmp), "%s\"%s\" ", buf, argv[i]); }
        strncpy(buf, tmp, (MIN(sizeof(buf), sizeof(tmp)) - 1)); /* This is unsigned. */
    }

    /* The length of a command is acquired. */
    if ( (len = (strlen(buf) + 1)) >= sizeof(buf) ) /* This is unsigned. */
    {   /* error */
        return -1;
    }

    /* A demand is notified. */
    if ( write(sock, buf, len) != (ssize_t) len )
    {   /* error */
        return -1;
    }

    /* A response is received. */
    return recv_response(sock, cb_func, timeout_sec);
}

/**
 * @fn int to_syscmm_listener( int argc, char ** argv, int (* cb_func)(int code, const char * msg), long timeout_sec )
 * @brief  A demand is notified.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @param  cb_func[in] : Callback function.
 * @param  timeout_sec[in] : Time out. (seconds)
 * @return It's 0 in case of success.
 */
int to_syscmm_listener( int argc, char ** argv, int (* cb_func)(int code, const char * msg), long timeout_sec )
{
    int sock = -1;
    int ret  = -1;

    /****start****/

    /* A socket is opened. */
    if ( (sock = socket_local_client("syscmm_upper", ANDROID_SOCKET_NAMESPACE_RESERVED, SOCK_STREAM)) < 0 )
    {   /* error */
        return -1;
    }

    /* A demand is notified. */
    ret = send_command(sock, argc, argv, cb_func, timeout_sec);

    /* A socket is closed. */
    close(sock);

    return ret;
}

#endif /* C_SYSCMM_LISTENER_CLIENT */
/**
 * END OF FILE
 */
