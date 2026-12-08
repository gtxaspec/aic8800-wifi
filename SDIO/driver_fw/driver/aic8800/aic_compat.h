/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Compatibility with newer kernels (up to 7.x), force-included into every
 * object of the SDIO driver. Each shim is guarded, so older kernels (3.10)
 * build unchanged.
 */
#ifndef AIC_COMPAT_H
#define AIC_COMPAT_H

#include <linux/version.h>
#include <linux/types.h>
#include <linux/timer.h>
#include <linux/preempt.h>

/* 6.15: del_timer*() renamed to timer_delete*() */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 15, 0)
#ifndef del_timer
#define del_timer(t)		timer_delete(t)
#endif
#ifndef del_timer_sync
#define del_timer_sync(t)	timer_delete_sync(t)
#endif
#endif

/* 6.16: from_timer() renamed to timer_container_of() */
#if !defined(from_timer) && defined(timer_container_of)
#define from_timer(var, cb, field)	timer_container_of(var, cb, field)
#endif

/* 6.x: in_irq() removed, in_hardirq() since 5.11 */
#if !defined(in_irq) && defined(in_hardirq)
#define in_irq()	in_hardirq()
#endif

/* 7.0: strncpy() removed from the kernel */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(7, 0, 0)
static inline char *aic_strncpy(char *dst, const char *src, size_t n)
{
	size_t i = 0;

	for (; i < n && src[i]; i++)
		dst[i] = src[i];
	for (; i < n; i++)
		dst[i] = '\0';
	return dst;
}
#define strncpy(d, s, n)	aic_strncpy(d, s, n)
#endif

/* 6.13: MODULE_IMPORT_NS() takes a string literal */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 13, 0)
#define AIC_VFS_NS	"VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver"
#else
#define AIC_VFS_NS	VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver
#endif

#endif /* AIC_COMPAT_H */
