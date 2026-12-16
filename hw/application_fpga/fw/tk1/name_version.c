// SPDX-FileCopyrightText: 2026 Tillitis AB <tillitis.se>
// SPDX-License-Identifier: BSD-2-Clause

#include <stdint.h>
#include <string.h>
#include <tkey/assert.h>
#include <tkey/debug.h>
#include <tkey/tk1_mem.h>

#include "name_version.h"
#include "proto.h"

static volatile uint32_t *ver = (volatile uint32_t *)TK1_MMIO_TK1_VERSION;
static volatile uint32_t *name0 = (volatile uint32_t *)TK1_MMIO_TK1_NAME0;
static volatile uint32_t *name1 = (volatile uint32_t *)TK1_MMIO_TK1_NAME1;

static const uint32_t fw_version = 6;

static void copy_name(uint8_t *buf, const size_t bufsiz, const uint32_t word)
{
	assert(bufsiz >= 4);
	assert(buf != NULL);

	buf[0] = word >> 24;
	buf[1] = word >> 16;
	buf[2] = word >> 8;
	buf[3] = word;
}

void print_hw_version(void)
{
	debug_puts("Hello, I'm firmware with");
	debug_puts(" tk1_name0:");
	debug_putinthex(*name0);
	debug_puts(" tk1_name1:");
	debug_putinthex(*name1);
	debug_puts(" tk1_version:");
	debug_putinthex(fw_version);
	debug_puts(" tk1_platform_version:");
	debug_putinthex(*ver);
	debug_lf();
}

void serialize_fw_name_version(uint8_t *buf)
{
	uint8_t *p = buf;

	// Identity comes from the TK1 core's MMIO registers.
	copy_name(p, CMDSIZE, *name0);
	p += 4;
	copy_name(p, CMDSIZE - 4, *name1);
	p += 4;
	memcpy(p, (const void *)&fw_version, 4);
	p += 4;
	memcpy(p, (const void *)ver, 4);
}
