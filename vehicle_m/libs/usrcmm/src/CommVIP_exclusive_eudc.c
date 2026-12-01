/*
 * CommVIP_exclusive_eudc.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_COMMVIP_EXCLUSIVE_EUDC
#define C_COMMVIP_EXCLUSIVE_EUDC

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "syscmm_pseudo_data_frame_format.h"

/**
 * macro
 */
/**
 * @brief Command execution.
 */
#define command_exec(...)                                                                    \
({                                                                                           \
    int  __ret       = 0;                                                                    \
    int  __func_ret  = -1;                                                                   \
    char __cmd[1024] = "";                                                                   \
                                                                                             \
    __func_ret = snprintf(__cmd, sizeof(__cmd), __VA_ARGS__);                                \
    if ( (0 <= __func_ret) && (__func_ret < (int) sizeof(__cmd)) )                           \
    {   /* Command execution. */                                                             \
        int __status = system(__cmd);                                                        \
        if ( WIFEXITED(__status) && (((int) WEXITSTATUS(__status)) == 0) ) {} /* Success. */ \
        else { __ret = -1; } /* Error. */                                                    \
    }                                                                                        \
    else { __ret = -1; } /* Error. */                                                        \
    (__ret);                                                                                 \
})

/**
 * function
 */
/**
 * @fn int _send_back( size_t dl, unsigned char * df )
 * @brief  Send back.
 * @date   2024.08.23
 * @author Kenji Masuda
 * @param  dl[in] : Data frame length.
 * @param  df[in] : Data frame.
 * @return It's 0 in case of success.
 */
static
int _send_back( size_t dl, unsigned char * df )
{
    char   string[1024] = "";
    size_t i            = 0;

    /****start****/

    for ( ; i < dl; i++ )
    {
        char tmp[8] = "";
        int  sn     = snprintf(tmp, sizeof(tmp), "%d,", df[i]);
        if ( (0 <= sn) && (sn < (int) sizeof(tmp)) )
        {
            if ( (strlen(string) + strlen(tmp)) < sizeof(string) )
            {
                (void) strcat(string, tmp);
            }
            else
            {
                return -1;
            }
        }
        else
        {
            return -1;
        }
    }

#ifdef LINUX_TEST
    printf("\n");
    printf("sdc 1 debug send_back2 %s > /dev/null"
        , string);
    printf("\n");
    return 0;
#else /* LINUX_TEST */
    return command_exec("sdc 1 debug send_back2 %s > /dev/null"
        , string);
#endif /* LINUX_TEST */
}

/**
 * @fn int send_back1( unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
 * @brief  Send back.
 * @date   2024.08.23
 * @author Kenji Masuda
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opc_ext[in] : Extend ope code.
 * @param  p_data[in] : Data.
 * @param  length[in] : Data length.
 * @return It's 0 in case of success.
 */
static
int send_back1( unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
{
    PseudoDataFrame pseudo_data_frame = { 0, }; /* Pseudo data frame. */

    /****start****/

    /* Make pseudo data frame (CommVIP). */
    if ( !MakePseudoDataFrame_CommVIP(&pseudo_data_frame
        , category, opc, opc_ext, length, p_data)
    )
    {   /* Success. -> Send back. */
        return _send_back(sizeof(pseudo_data_frame), (unsigned char *) &pseudo_data_frame);
    }
    return -1;
}

/**
 * @fn int send_back2( unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
 * @brief  Send back.
 * @date   2024.08.23
 * @author Kenji Masuda
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opc_ext[in] : Extend ope code.
 * @param  p_data[in] : Data.
 * @param  length[in] : Data length.
 * @return It's 0 in case of success.
 */
static
int send_back2( unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
{
    PseudoDataFrame pseudo_data_frame_array[PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_MAX] = { 0, }; /* Pseudo data frame array. */
    unsigned int    num                                                                   = 0U; /* Number of parts. */

    /****start****/

    /* Make pseudo data frame (CommVIP-Long-Part) array. */
    if ( ((num = MakePseudoDataFrame_CommVIPLong_Part(pseudo_data_frame_array
            , category, opc, opc_ext, length, p_data
            )
        ) > 0U)
    )
    {   /* Success. */
        unsigned int i = 0U;
        for ( ; i < num; i++ )
        {   /* Send back. */
            if ( _send_back(sizeof(pseudo_data_frame_array[i]), (unsigned char *) &pseudo_data_frame_array[i]) )
            {   /* Error. */
                return -1;
            }
        }
        return 0; /* Success. */
    }
    return -1; /* Error. */
}

/**
 * @fn int send_back( unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
 * @brief  Send back.
 * @date   2024.08.23
 * @author Kenji Masuda
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opc_ext[in] : Extend ope code.
 * @param  p_data[in] : Data.
 * @param  length[in] : Data length.
 * @return It's 0 in case of success.
 */
static
int send_back( unsigned int category, unsigned int opc, unsigned int opc_ext, unsigned char * p_data, unsigned int length )
{
    /****start****/

    if ( LONG_DATA_MUST_BE_USED(length) )
    {
        return send_back2(category, opc, opc_ext, p_data, length);
    }
    else
    {
        return send_back1(category, opc, opc_ext, p_data, length);
    }
}

/**
 * @fn int main( int argc, char * argv[] )
 * @brief  Main function.
 * @date   2024.08.23
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return It's 0 in case of success.
 */
int main( int argc, char * argv[] )
{
    int ret = 0;

    /****start****/

    /* Arguments is checked. */
    if ( argc >= 4 )
    {   /* Valid arguments. -> Make CommVIP command. */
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
        {   /* Can not make CommVIP command because data is too long. */
            printf("Data length is too long.\n");
            ret = 127;
        }
        else
        {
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

            /* Send back. */
            if ( !send_back(category, opc, opc_ext, data, length) )
            {   /* Success. */
                printf("Successfully echo from dummy VIP. (CommVIP command (category:%u opc:%u opc_ext:%u length:%u))\n"
                    , category, opc, opc_ext, length);
            }
            else
            {   /* Error. */
                printf("Failed to echo from dummy VIP. (CommVIP command (category:%u opc:%u opc_ext:%u length:%u))\n"
                    , category, opc, opc_ext, length);
                ret = 127;
            }
        }
    }
    else
    {   /* Invalid arguments. */
        printf("Invalid CommVIP command.\n");
        ret = 127;
    }
    return ret;
}

#endif /* C_COMMVIP_EXCLUSIVE_EUDC */
/**
 * END OF FILE
 */
