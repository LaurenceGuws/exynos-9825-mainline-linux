/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _LINUX_NOTE10_MM3B8C_H
#define _LINUX_NOTE10_MM3B8C_H

#include <linux/compiler.h>
#include <linux/types.h>

enum note10_c_state {
	NOTE10_C_OFF,
	NOTE10_C_READY,
	NOTE10_C_ARMED,
	NOTE10_C_CORE,
	NOTE10_C_ENTERED,
	NOTE10_C_COMPLETE,
	NOTE10_C_DONE,
	NOTE10_C_FAILED,
};

enum note10_c_failure {
	NOTE10_C_PROTOCOL,
	NOTE10_C_MISSING,
	NOTE10_C_VALIDATION,
};

struct note10_c_witness {
	unsigned long pfn;
	void *bridge;
	unsigned int order;
	unsigned int state;
	bool seen_any;
	bool seen_tail;
};

#ifdef CONFIG_ARM64
extern struct note10_c_witness note10_c_witness;

static __always_inline bool note10_c_active(void)
{
	return READ_ONCE(note10_c_witness.state) != NOTE10_C_OFF;
}
#else
static __always_inline bool note10_c_active(void)
{
	return false;
}
#endif

struct page;
void note10_c_begin(void *bridge);
void note10_c_arm(unsigned long pfn, unsigned int order, unsigned long end);
void note10_c_bind(unsigned long pfn, unsigned int order);
void note10_c_consume(unsigned long pfn, unsigned int order);
void note10_c_done(unsigned long pages);
void __noreturn note10_c_fail(enum note10_c_failure failure);
void __noreturn note10_c_publish(void *bridge);

#endif
