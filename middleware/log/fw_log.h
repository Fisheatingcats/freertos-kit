#ifndef FW_LOG_H
#define FW_LOG_H

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FW_LOG_LEVEL_ERR  = 0,
    FW_LOG_LEVEL_WARN = 1,
    FW_LOG_LEVEL_INFO = 2,
    FW_LOG_LEVEL_DBG  = 3
} fw_log_level_t;

void fw_log_init(void);
void fw_log_printf(fw_log_level_t level, const char *tag, const char *fmt, ...);

#define LOG_E(tag, fmt, ...) fw_log_printf(FW_LOG_LEVEL_ERR,  tag, fmt, ##__VA_ARGS__)
#define LOG_W(tag, fmt, ...) fw_log_printf(FW_LOG_LEVEL_WARN, tag, fmt, ##__VA_ARGS__)
#define LOG_I(tag, fmt, ...) fw_log_printf(FW_LOG_LEVEL_INFO, tag, fmt, ##__VA_ARGS__)
#define LOG_D(tag, fmt, ...) fw_log_printf(FW_LOG_LEVEL_DBG,  tag, fmt, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* FW_LOG_H */
