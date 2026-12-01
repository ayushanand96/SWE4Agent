/*
 * syscmm_listener_client.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_LISTENER_CLIENT
#define H_SYSCMM_LISTENER_CLIENT

/**
 * function
 */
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
int to_syscmm_listener( int argc, char ** argv, int (* cb_func)(int code, const char * msg), long timeout_sec );

#endif /* H_SYSCMM_LISTENER_CLIENT */
/**
 * END OF FILE
 */
