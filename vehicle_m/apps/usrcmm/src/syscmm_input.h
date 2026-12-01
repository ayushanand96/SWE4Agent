/*
 * syscmm_input.h
 *
 * Copyright(c) 2018 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_INPUT
#define H_SYSCMM_INPUT

/**
 * function
 */
/**
 * @fn int SysCmmInput( unsigned short code, signed char value )
 * @brief  Input request.
 * @date   2018/04/20
 * @author Kenji Masuda
 * @param  code[in] : Input code. (SYSuCOM)
 * @param  value[in] : Input value. (SYSuCOM)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmInput( unsigned short code, signed char value ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmInput( unsigned short code, signed char value );

#endif /* H_SYSCMM_INPUT */
/**
 * END OF FILE
 */
