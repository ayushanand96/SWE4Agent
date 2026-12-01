/*
 * sdc.c
 *
 * Copyright(c) 2015 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SDC
#define C_SDC

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include "syscmm_listener_common.h"
#include "syscmm_listener_client.h"

/**
 * macro
 */
/**
 * @brief Command execution.
 */
#define command_exec(...)                                                                   \
({                                                                                          \
    int  __ret      = 0;                                                                    \
    int  __func_ret = -1;                                                                   \
    char __cmd[256] = "";                                                                   \
                                                                                            \
    __func_ret = snprintf(__cmd, sizeof(__cmd), __VA_ARGS__);                               \
    if ( (0 <= __func_ret) && (__func_ret < (int) sizeof(__cmd)) )                          \
    {   /* Command execution. */                                                            \
        int __status = system(__cmd);                                                       \
        if ( WIFEXITED(__status) && (((int) WEXITSTATUS(__status)) == 0) ) {} /* success */ \
        else { __ret = -1; } /* error */                                                    \
    }                                                                                       \
    else { __ret = -1; } /* error */                                                        \
    (__ret);                                                                                \
})

/**
 * enum
 */
/**
 * @brief Exit code.
 */
typedef enum _e_exit_code_type
{
    EXIT_CODE_TYPE_SUCCESS = 0,
    EXIT_CODE_TYPE_INVALID_ARGS,
    EXIT_CODE_TYPE_COMMAND_NOT_ACCEPTED_BY_SYSCMMD,
    EXIT_CODE_TYPE_FAILED_SYSCMMD_COMMUNICATION,
    EXIT_CODE_TYPE_FAILED_CP,
    EXIT_CODE_TYPE_UNKNOWN_ERROR,
    EXIT_CODE_TYPE_MAX = 10,
} e_exit_code_type;

/**
 * function
 */
/**
 * @fn int log_dump_callback_func( int code, const char * msg )
 * @brief  Callback function. (SYSuCOM log dump)
 * @date   2018.10.05
 * @author Kenji Masuda
 * @param  code[in] : Code.
 * @param  msg[in] : Message.
 * @return If it is not 0, processing continues.
 */
static int log_dump_callback_func( int code, const char * msg )
{
    static int is_done_wait = 0;

    /****start****/

    /* Log output. */
    printf("(%03d) %s\n", code, msg);

    if ( !is_done_wait )
    {   /* ## Wait for SYSuCOM log dump request acceptance. ## */
        if ( (RESPONSE_CODE_COMMAND_RESULT_START <= code) && (code < RESPONSE_CODE_NOTIFY_START) )
        {   /* SYSuCOM log dump request accepted. */
            switch ( code )
            {
            case RESPONSE_CODE_COMMAND_RESULT_OK :
                /* success */
                is_done_wait = 1; /* Next, it waits for SYSuCOM log dump response. */
                break;
            default :
                /* error */
                exit(EXIT_CODE_TYPE_COMMAND_NOT_ACCEPTED_BY_SYSCMMD); /* Error exit. */
                break;
            }
        }
    }
    else
    {   /* ## Wait for SYSuCOM log dump response. ## */
        if ( code == RESPONSE_CODE_NOTIFY_LOG_DUMP_RES )
        {   /* SYSuCOM log dump response. */
            int result_code = ((int) strtol(msg, NULL, 0));
            switch ( result_code )
            {
            case 0 :
                /* success */
                return 0; /* Done. */
            default :
                /* error */
                exit(((result_code >= EXIT_CODE_TYPE_MAX) ? result_code : EXIT_CODE_TYPE_UNKNOWN_ERROR)); /* Error exit. */
                break;
            }
        }
    }
    return 1; /* Continue. */
}

/**
 * @fn int log_dump_main( int argc, const char * argv[] )
 * @brief  Main function. (SYSuCOM log dump)
 * @date   2018.10.05
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return Always EXIT_CODE_TYPE_SUCCESS.
 */
static int log_dump_main( int argc, const char * argv[] )
{
    const char * _argv[] =
    {
        [0] = ("1"),
        [1] = ("normal"),
        [2] = ("log_dump_request"),
        [3] = ("0"),
        [4] = ("0"),
    };

    /****start****/

    /* Arguments is checked. */
    if ( argc < 3 ) { exit(EXIT_CODE_TYPE_INVALID_ARGS); } /* Invalid arguments. -> Error exit. */

    /* A demand (SYSuCOM log dump request) is notified to Inter-CPU communication daemon. */
    if ( to_syscmm_listener((sizeof(_argv) / sizeof(_argv[0])), (char **) _argv, log_dump_callback_func, (long) strtol(argv[2], NULL, 0)) ) { exit(EXIT_CODE_TYPE_FAILED_SYSCMMD_COMMUNICATION); } /* error -> Error exit. */

    /* Copy SYSuCOM log dump file. */
    if ( command_exec("cp -rf %s %s", "/log/syscmm/SYSuCOM.log", argv[1]) ) { exit(EXIT_CODE_TYPE_FAILED_CP); } /* error -> Error exit. */
    return EXIT_CODE_TYPE_SUCCESS;
}

/**
 * @fn int monitor_callback_func( int code, const char * msg )
 * @brief  Callback function. (Monitoring)
 * @date   2018.10.05
 * @author Kenji Masuda
 * @param  code[in] : Code.
 * @param  msg[in] : Message.
 * @return If it is not 0, processing continues. (Always not 0)
 */
static int monitor_callback_func( int code, const char * msg )
{
    /****start****/

    /* Log output. */
    if ( code >= RESPONSE_CODE_NOTIFY_START ) { printf("(%03d) %s\n", code, msg); }
    return 1; /* Continue. */
}

/**
 * @fn int monitor_main( int argc, const char * argv[] )
 * @brief  Main function. (Monitoring)
 * @date   2018.10.05
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return Always EXIT_CODE_TYPE_SUCCESS.
 */
static int monitor_main( int argc, const char * argv[] )
{
    const char * _argv[] =
    {
        [0] = ("1"),
        [1] = ("normal"),
        [2] = ("dummy"),
    };

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) argc;
    (void) argv;

    /* A demand (Dummy) is notified to Inter-CPU communication daemon. */
    if ( to_syscmm_listener((sizeof(_argv) / sizeof(_argv[0])), (char **) _argv, monitor_callback_func, -1) ) { exit(EXIT_CODE_TYPE_FAILED_SYSCMMD_COMMUNICATION); } /* error -> Error exit. */
    return EXIT_CODE_TYPE_SUCCESS;
}

/**
 * @fn int main( int argc, const char * argv[] )
 * @brief  Main function.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return Always EXIT_CODE_TYPE_SUCCESS.
 */
int main( int argc, const char * argv[] )
{
    /****start****/

    if ( 0 ) {}
    else if ( (argc >= 1) && (!strcmp("sdcld", argv[0])) ) { return log_dump_main(argc, argv); } /* SYSuCOM log dump. */
    else if ( (argc >= 1) && (!strcmp("sdcm", argv[0])) ) { return monitor_main(argc, argv); } /* Monitoring. */

    /* Arguments is checked. */
    if ( argc >= 2 )
    {   /* OK -> A demand is notified to Inter-CPU communication daemon. */
        int ret = to_syscmm_listener((argc - 1), (char **) &argv[1], NULL, (long) 10);
//        printf("(%d)\n", ret);
    }
    return EXIT_CODE_TYPE_SUCCESS;
}

#endif /* C_SDC */
/**
 * END OF FILE
 */
