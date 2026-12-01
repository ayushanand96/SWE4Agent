#ifndef CANLIB_TEST_LOG_H
#define CANLIB_TEST_LOG_H
static inline void canlib_test_log(const char *format, ...) { (void)format; }
#define ALOGE(...) canlib_test_log(__VA_ARGS__)
#define ALOGD(...) canlib_test_log(__VA_ARGS__)
#endif
