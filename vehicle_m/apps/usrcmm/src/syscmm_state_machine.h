/*
 * syscmm_state_machine.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_STATE_MACHINE
#define H_SYSCMM_STATE_MACHINE

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmStateMachine( SysCmmState * pState, SysCmmEvent event, SysCmmFrame * pFrame )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.04.21
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @return It's 0 in case of success.
 */
int SysCmmStateMachine( SysCmmState * pState, SysCmmEvent event, SysCmmFrame * pFrame );

#endif /* H_SYSCMM_STATE_MACHINE */
/**
 * END OF FILE
 */
