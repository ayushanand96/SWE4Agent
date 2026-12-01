/*
 * accc.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_ACCC
#define C_ACCC

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <usr/include/linux/accc_interface.h>

/**
 * function
 */
/**
 * @fn void accc_recv( void )
 * @brief  Received from ACC control device.
 * @date   2015.06.17
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
static void accc_recv( void )
{
    int            fd = -1;
    stc_accc_event event;

    /****start****/

    if ( (fd = open("/dev/accc", O_RDWR, 0)) >= 0 )
    {
        while (1)
        {
            int ret = -1;
            ssize_t len = -1;
            fd_set readfds;
            int max = 0;
            FD_ZERO(&readfds);
            FD_SET(fd, &readfds);
            max = fd;
            if ( (select(max + 1, &readfds, NULL, NULL, NULL) > 0) && FD_ISSET(fd, &readfds) )
            {
                if ( (len = read(fd, &event, sizeof(event))) >= 0 ) { ret = 0; }
                printf(">> accc user process : %s : (%s(%d)) (%s)\n", "RECV", cnv_event_type_string(event.type), (int) event.type, (ret ? "ERROR" : "SUCCESS"));
            }
        }
        close(fd);
    }
    return;
}

/**
 * @fn int accc_send( stc_accc_request * p_request )
 * @brief  ACC control device is controlled.
 * @date   2015.06.17
 * @author Kenji Masuda
 * @param  p_request[in] : Request.
 * @return It's 0 in case of success.
 */
static int accc_send( stc_accc_request * p_request )
{
    int fd  = -1;
    int ret = -1;

    /****start****/

    /* ACC control device is opened. */
    if ( (fd = open("/dev/accc", O_RDWR, 0)) >= 0 )
    {   /* ACC control device is controlled. */
        if ( write(fd, p_request, sizeof(*p_request)) == ((ssize_t) sizeof(*p_request)) ) { ret = 0; }

        /* ACC control device is closed. */
        close(fd);
    }
    return ret;
}

/**
 * @fn int main( int argc, const char *argv[] )
 * @brief  Main function.
 * @date   2015.06.17
 * @author Kenji Masuda
 * @param  argc[in] : Command-line argument.
 * @param  argv[in] : The number of command-line arguments.
 * @return 0
 */
int main( int argc, const char *argv[] )
{
    int ret = -1;

    /****start****/

    /* An argument is checked. */
    if ( argc < 2 )
    {   /* error */
        printf(">> accc user process : none command!! : \n");
        return 0;
    }

    /* Processing is branched according to the second argument of a command line. */
    if ( !strcmp("set_group", argv[1]) && argc >= 4 )
    {   /***********************/
        /* set_group           */
        /***********************/
        stc_accc_request request;
        request.type              = ACCC_REQUEST_TYPE_SET_GROUP;
        request.data_set_group.id = (e_accc_group_id) strtoul(argv[2], NULL, 0);
        request.data_set_group.on = (unsigned char) (!strcmp(argv[3], "on") ? 1 : 0);
        printf(">> accc user process : %s : (%s(%d)) (%s)\n", argv[1], cnv_group_id_string(request.data_set_group.id), (int) request.data_set_group.id, (request.data_set_group.on ? "Hi" : "Lo"));
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("get_group", argv[1]) && argc >= 3 )
    {   /***********************/
        /* get_group           */
        /***********************/
        stc_accc_request request;
        request.type              = ACCC_REQUEST_TYPE_GET_GROUP;
        request.data_get_group.id = (e_accc_group_id) strtoul(argv[2], NULL, 0);
        request.data_get_group.on = 0;
        printf(">> accc user process : %s : (%s(%d))\n", argv[1], cnv_group_id_string(request.data_get_group.id), (int) request.data_set_group.id);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s) (%s)\n", argv[1], (request.data_get_group.on ? "Hi" : "Lo"), (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("set_gpio", argv[1]) && argc >= 4 )
    {   /***********************/
        /* set_gpio            */
        /***********************/
        stc_accc_request request;
        request.type               = ACCC_REQUEST_TYPE_SET_GPIO;
        request.data_set_gpio.gpio = (unsigned) strtoul(argv[2], NULL, 0);
        request.data_set_gpio.on   = (unsigned char) (!strcmp(argv[3], "on") ? 1 : 0);
        printf(">> accc user process : %s : (%04d) (%s)\n", argv[1], request.data_set_gpio.gpio, (request.data_set_gpio.on ? "Hi" : "Lo"));
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("get_gpio", argv[1]) && argc >= 3 )
    {   /***********************/
        /* get_gpio            */
        /***********************/
        stc_accc_request request;
        request.type               = ACCC_REQUEST_TYPE_GET_GPIO;
        request.data_get_gpio.gpio = (unsigned) strtoul(argv[2], NULL, 0);
        request.data_get_gpio.on   = 0;
        printf(">> accc user process : %s : (%04d)\n", argv[1], (int) request.data_set_gpio.gpio);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s) (%s)\n", argv[1], (request.data_set_gpio.on ? "Hi" : "Lo"), (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("show", argv[1]) && argc >= 2 )
    {   /***********************/
        /* show                */
        /***********************/
        stc_accc_request request;
        request.type = ACCC_REQUEST_TYPE_SHOW;
        printf(">> accc user process : %s : \n", argv[1]);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("send_kernel", argv[1]) && argc >= 3 )
    {   /***********************/
        /* send_kernel         */
        /***********************/
        stc_accc_request request;
        request.type                        = ACCC_REQUEST_TYPE_SEND_KERNEL;
        request.data_send_kernel.event.type = (e_accc_event_type) strtoul(argv[2], NULL, 0);
        printf(">> accc user process : %s : (%s(%d))\n", argv[1], cnv_event_type_string(request.data_send_kernel.event.type), (int) request.data_send_kernel.event.type);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("send_user", argv[1]) && argc >= 3 )
    {   /***********************/
        /* send_user           */
        /***********************/
        stc_accc_request request;
        request.type                      = ACCC_REQUEST_TYPE_SEND_USER;
        request.data_send_user.event.type = (e_accc_event_type) strtoul(argv[2], NULL, 0);
        printf(">> accc user process : %s : (%s(%d))\n", argv[1], cnv_event_type_string(request.data_send_user.event.type), (int) request.data_send_user.event.type);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("wake_up_kernel", argv[1]) && argc >= 2)
    {   /***********************/
        /* wake_up_kernel      */
        /***********************/
        stc_accc_request request;
        request.type = ACCC_REQUEST_TYPE_WAKE_UP_KERNEL;
        printf(">> accc user process : %s : \n", argv[1]);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
    else if ( !strcmp("wake_up_user", argv[1]) && argc >= 2 )
    {   /***********************/
        /* wake_up_user        */
        /***********************/
        stc_accc_request request;
        request.type = ACCC_REQUEST_TYPE_WAKE_UP_USER;
        printf(">> accc user process : %s : \n", argv[1]);
        ret = accc_send(&request);
        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
    }
//    else if ( !strcmp("recv", argv[1]) )
//    {   /***********************/
//        /* recv                */
//        /***********************/
//        printf(">> accc user process : %s : \n", argv[1]);
//        accc_recv();
//        ret = 0;
//        printf("<< accc user process : %s : (%s)\n", argv[1], (ret ? "ERROR" : "SUCCESS"));
//    }
    else
    {   /* error */
        printf(">> accc user process : unknown command!! : \n");
    }

    return 0;
}

#endif /* C_ACCC */
/**
 * END OF FILE
 */
