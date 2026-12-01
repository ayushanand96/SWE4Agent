# ---------------------------------
# Makefile
# ---------------------------------

# ---------------------------------
# libsyscmmd.so
# ---------------------------------
TARGET_SO_MACRO  := -D_LARGEFILE_SOURCE -D_LARGEFILE64_SOURCE -DLINUX_TEST
TARGET_SO_TARGET := libsyscmmd.so
TARGET_SO_CC     := gcc
TARGET_SO_LIB    := 
TARGET_SO_SRC    := ../lib/so_main.c \
                    ../lib/queue_api.c \
                    ../lib/list.c \
                    ../lib/connect_app_queue.c \
                    ../lib/response_wait_queue.c \
                    ../lib/request_queue.c \
                    ../lib/file_api.c \
                    ../lib/calc_api.c \
                    ../lib/debug.c \
                    ../lib/settings_api.c \
                    ../lib/cfglib_for_syscmmd_api.c \

$(TARGET_SO_TARGET) :
	$(TARGET_SO_CC) -shared $(TARGET_SO_MACRO) $(TARGET_SO_SRC) -o $(TARGET_SO_TARGET) $(TARGET_SO_LIB) -m32 -lpthread -Wformat-truncation=0

# ---------------------------------
# syscmmd
# ---------------------------------
TARGET_MACRO  := -D_LARGEFILE_SOURCE -D_LARGEFILE64_SOURCE -DLINUX_TEST
TARGET_TARGET := syscmmd
TARGET_CC     := gcc
TARGET_LIB    := ./libsyscmmd.so
TARGET_SRC    := dummy_main.c \
                 syscmm_daemon.c \
                 syscmm_thread_keepalive.c \
                 syscmm_thread_send.c \
                 syscmm_thread_recv.c \
                 syscmm_thread_recv_th.c \
                 syscmm_threads_ctrl.c \
                 syscmm_sys_communication.c \
                 syscmm_app_communication.c \
                 syscmm_accc_communication.c \
                 syscmm_analyze.c \
                 syscmm_state_machine.c \
                 syscmm_wait.c \
                 syscmm_wait_ack.c \
                 syscmm_time.c \
                 syscmm_misc.c \

TARGET_INCLUDE := -I../lib -I../../../libs/usrcmm/src -I../KERNEL_OBJ

# Source file of SYSuCOM emulator.
TARGET_SRC += emulate_SYSuCOM.c

# Source file of handling pseudo data frame for SYSuCOM emulator.
TARGET_SRC += handle_pseudo_data_frame.c

# Source file of logging CommVIP.
TARGET_SRC += CommVIP_log.c

# Add include paths for source file of handling pseudo data frame.
TARGET_INCLUDE += -I../dummy/CommVIP

# Source file of ACCC emulator.
TARGET_SRC += emulate_accc.c

# Source file of VIP-RTC converter.
TARGET_SRC += VIP_RTC.c

# Source file of Time Synchronization with PVM.
TARGET_SRC += PVM_time_sync.c

# Macro to adjust receive interval time (Seconds).
#  Only if necessary.
#TARGET_MACRO += -DRECV_INTERVAL_TIME_SEC=1

$(TARGET_TARGET) :
	$(TARGET_CC) $(TARGET_MACRO) $(TARGET_INCLUDE) $(TARGET_SRC) -o $(TARGET_TARGET) $(TARGET_LIB) -m32 -lpthread -Wformat-truncation=0

# ---------------------------------
# End of file
# ---------------------------------
