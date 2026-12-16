#ifndef AIC_LINUX73_COMPAT_H
#define AIC_LINUX73_COMPAT_H

#include <linux/version.h>
#include <linux/timer.h>
#include <linux/interrupt.h>
#include <linux/string.h>

#if LINUX_VERSION_CODE >= KERNEL_VERSION(7, 0, 0)
#define del_timer timer_delete
#define del_timer_sync timer_delete_sync
#define from_timer(var, timer, member) container_of(timer, typeof(*var), member)
#define in_irq in_hardirq
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(7, 3, 0)
/* Preserve strncpy's fixed-width copy and NUL-padding contract. */
static inline char *aic_strncpy(char *dest, const char *src, size_t count)
{
    size_t len = strnlen(src, count);

    memcpy(dest, src, len);
    memset(dest + len, 0, count - len);
    return dest;
}
#define strncpy aic_strncpy
#endif

#endif
