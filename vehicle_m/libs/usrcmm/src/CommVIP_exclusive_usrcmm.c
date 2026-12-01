/*
 * CommVIP_exclusive_usrcmm.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_COMMVIP_EXCLUSIVE_USRCMM
#define C_COMMVIP_EXCLUSIVE_USRCMM

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <usrcmmlib.h>

/**
 * macro
 */
/**
 * @brief Log format.
 */
#define PRINT_LOG_TITLE_FORMAT "(%04d/%04d) %-32s : "

/**
 * @brief Log output.
 */
#define print_log(...) printf(__VA_ARGS__)

/**
 * @brief Log output. (Memory dump)
 */
#define memory_dump(_buf, _len)                                                                                                                                                       \
({                                                                                                                                                                                    \
    const unsigned char * __buf = (const unsigned char *) (_buf);                                                                                                                     \
    int __len = (int) (_len);                                                                                                                                                         \
    char __print_buf[512] = "";                                                                                                                                                       \
    char __print_buf_tmp[512] = "";                                                                                                                                                   \
    int __index = 0;                                                                                                                                                                  \
    if ( __buf && (__len > 0) )                                                                                                                                                       \
    {   /* Log header output. */                                                                                                                                                      \
        print_log(PRINT_LOG_TITLE_FORMAT "-------------------------------------------------------------------------------\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);   \
        print_log(PRINT_LOG_TITLE_FORMAT "-00-_-01-_-02-_-03-_-04-_-05-_-06-_-07-_-08-_-09-_-10-_-11-_-12-_-13-_-14-_-15-\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);   \
        /* Memory dump. */                                                                                                                                                            \
        for ( __index = 0; __index < __len; __index++ )                                                                                                                               \
        {   /* Memory dump. (1 byte accumulation) */                                                                                                                                  \
            snprintf(__print_buf, sizeof(__print_buf), "%s0x%02x%s", __print_buf_tmp, (int) __buf[__index], ( (((__index + 1) % 16) == 0) || ((__index + 1) == __len) ) ? "" : "," ); \
            snprintf(__print_buf_tmp, sizeof(__print_buf_tmp), "%s", __print_buf);                                                                                                    \
            if ( (((__index + 1) % 16) == 0) || ((__index + 1) == __len) )                                                                                                            \
            {   /* Memory dump. (16 byte log output) -> One line log output. */                                                                                                       \
                print_log(PRINT_LOG_TITLE_FORMAT "%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, __print_buf);                                                           \
                memset(__print_buf, 0x00, sizeof(__print_buf));                                                                                                                       \
                memset(__print_buf_tmp, 0x00, sizeof(__print_buf_tmp));                                                                                                               \
            }                                                                                                                                                                         \
        }                                                                                                                                                                             \
        /* Log footer output. */                                                                                                                                                      \
        print_log(PRINT_LOG_TITLE_FORMAT "-------------------------------------------------------------------------------\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);   \
    }                                                                                                                                                                                 \
    (0);                                                                                                                                                                              \
})

/**
 * function
 */
/**
 * @fn void logging( const char * msg, const unsigned int category, const unsigned int opc, const unsigned int opc_ext, const unsigned char * p_data, const unsigned int length )
 * @brief  Log output user communication data.
 * @date   2024.07.22
 * @author Kenji Masuda
 * @param  msg[in] : Message.
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opc_ext[in] : Extend ope code.
 * @param  p_data[in] : Data.
 * @param  length[in] : Data length.
 * @return -
 */
#define logging_send(a, b, c, d, e) logging("Send", (a), (b), (c), (d), (e)) /* Log output user communication data as they are sent. */
#define logging_recv(a, b, c, d, e) logging("Receive", (a), (b), (c), (d), (e)) /* Log output user communication data as they are received. */
static
void logging( const char * msg, const unsigned int category, const unsigned int opc, const unsigned int opc_ext, const unsigned char * p_data, const unsigned int length )
{
    static
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

    int is_valid_data = (0 < length)
        && (p_data != NULL); /* Valid data? */

    /****start****/

    (void) pthread_mutex_lock(&lock); /* ## LOCK ## */

    print_log(PRINT_LOG_TITLE_FORMAT "===============================================================================\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__);
    print_log(PRINT_LOG_TITLE_FORMAT "%s : category=%u, opc=%u, opcExt=%u, length=%u, data=(%s)\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (msg ? msg : "None")
        , category, opc, opc_ext
        , length
        , (is_valid_data ? "See below" : "None")
    );
    memory_dump(p_data, length);
    print_log(PRINT_LOG_TITLE_FORMAT "===============================================================================\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__);

    (void) pthread_mutex_unlock(&lock); /* ## UNLOCK ## */
    return;
}

/**
 * @fn void usrcmm_cb( void * p, unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
 * @brief  Callback function.
 * @date   2023.12.22
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opc_ext[in] : Extend ope code.
 * @param  p_data[in] : Data.
 * @param  length[in] : Data length.
 * @return -
 */
static
void usrcmm_cb( void * p, unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p;

    logging_recv(category, opc, opc_ext, p_data, length);
    return;
}

/**
 * @fn int main( int argc, char * argv[] )
 * @brief  Main function.
 * @date   2023.12.22
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return It's 0 in case of success.
 */
int main( int argc, char * argv[] )
{
    void * p = NULL; /* User communication control information. */

    int socket_path_kind = 0; /* Socket path kind. */

    /****start****/

#ifdef LINUX_TEST
#else /* LINUX_TEST */
    if ( argc > 1 )
    {
        socket_path_kind = strtoul(argv[1], NULL, 0);
        argc -= 1; argv += 1;
    }

#endif /* LINUX_TEST */
    /* Start communication. */
    if ( (p = UsrCmmStartSelectSocketPathKind(usrcmm_cb, socket_path_kind)) != NULL )
    {   /* Success. -> Processing is branched according to the second argument of a command line. */
        if ( argc >= 4 )
        {   /* Send to VIP. */
            unsigned int  category   = strtoul(argv[1], NULL, 0);
            unsigned int  opc        = strtoul(argv[2], NULL, 0);
            unsigned int  opc_ext    = strtoul(argv[3], NULL, 0);
            unsigned char data[1024] = "";
            unsigned int  arg_index  = 4;
            unsigned int  length     = (argc - arg_index);
            unsigned int  index      = 0;
            int           is_autogen = ((argc >= 5) ? !strcmp("auto", argv[4]) : 0); /* Automatically generate data. */
            if ( is_autogen )
            {   /* Automatically generate data. -> Reset data length. */
                length = ((argc >= 6) ? strtoul(argv[5], NULL, 0) : 0UL);
            }
            if ( length > (unsigned int) sizeof(data) )
            {
                length = (unsigned int) sizeof(data);
                print_log(PRINT_LOG_TITLE_FORMAT "Too long, Data length was clipped to %u.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, length);
            }
            for ( ; index < length; arg_index++, index++ )
            {
                if ( is_autogen )
                {   /* Automatically generate data. -> Set data. */
                    data[index] = ((argc >= 7) ? strtoul(argv[6], NULL, 0) : 0UL);
                }
                else
                {
                    data[index] = strtoul(argv[arg_index], NULL, 0);
                }
            }

            print_log(PRINT_LOG_TITLE_FORMAT "Send to VIP.\n\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

            /* Send to VIP. (Run) */
            if ( !UsrCmmSend(p, category, opc, opc_ext, data, length) )
            {   /* Success. */
                logging_send(category, opc, opc_ext, data, length);
            }
            else
            {   /* Error. */
                print_log(PRINT_LOG_TITLE_FORMAT "Failed to send to VIP.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
            }

            /* Stop communication. */
            if ( UsrCmmStop(p) )
            {   /* Error. */
                print_log(PRINT_LOG_TITLE_FORMAT "Communication stop fail.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
            }
        }
        else
        {   /* Monitoring VIP. */
            print_log(PRINT_LOG_TITLE_FORMAT "Monitoring VIP.\n\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

            while (1) { sleep(10000); }
            /***********************************/
            /* warning! This is not performed. */
            /***********************************/
        }
    }
    else
    {   /* Error. */
        print_log(PRINT_LOG_TITLE_FORMAT "Communication start fail.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    }
    return 0;
}

#endif /* C_COMMVIP_EXCLUSIVE_USRCMM */
/**
 * END OF FILE
 */
