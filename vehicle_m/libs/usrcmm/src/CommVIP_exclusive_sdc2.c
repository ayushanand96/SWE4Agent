/*
 * CommVIP_exclusive_sdc2.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_COMMVIP_EXCLUSIVE_SDC2
#define C_COMMVIP_EXCLUSIVE_SDC2

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <usrcmmlib.h>

/**
 * function
 */
/**
 * @fn int main( int argc, char * argv[] )
 * @brief  Main function.
 * @date   2024.03.27
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return It's 0 in case of success.
 */
int main( int argc, char * argv[] )
{
    void * p = NULL; /* User communication control information. */

    int ret = 0;

    /****start****/

    /* Start communication. */
    if ( (p = UsrCmmStart(NULL)) != NULL )
    {   /* Success. -> Arguments is checked. */
        if ( argc >= 4 )
        {   /* Valid arguments. -> Make CommVIP command. */
            unsigned int  category   = strtoul(argv[1], NULL, 0);
            unsigned int  opc        = strtoul(argv[2], NULL, 0);
            unsigned int  opc_ext    = strtoul(argv[3], NULL, 0);
            unsigned char data[1024] = "";
            unsigned int  arg_index  = 4;
            unsigned int  length     = (argc - arg_index);
            unsigned int  index      = 0;
            if ( length > (unsigned int) sizeof(data) )
            {   /* Can not make CommVIP command because data is too long. */
                printf("Data length is too long.\n");
                ret = 127;
            }
            else
            {
                for ( ; index < length; arg_index++, index++ )
                {
                    data[index] = strtoul(argv[arg_index], NULL, 0);
                }

                /* Send to VIP. */
                if ( !UsrCmmSend(p, category, opc, opc_ext, data, length) )
                {   /* Success. */
                    printf("Successfully send to VIP. (CommVIP command (category:%u opc:%u opc_ext:%u length:%u) was sent)\n"
                        , category, opc, opc_ext, length);
                }
                else
                {   /* Error. */
                    printf("Failed to send to VIP. (CommVIP command (category:%u opc:%u opc_ext:%u length:%u) was not sent)\n"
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

        /* Stop communication. */
        if ( UsrCmmStop(p) )
        {   /* Error. */
            printf("Communication stop fail.\n");
            ret = 127;
        }
    }
    else
    {   /* Error. */
        printf("Communication start fail.\n");
        ret = 127;
    }
    return ret;
}

#endif /* C_COMMVIP_EXCLUSIVE_SDC2 */
/**
 * END OF FILE
 */
