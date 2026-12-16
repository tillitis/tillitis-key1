// SPDX-FileCopyrightText: 2026 Tillitis AB <tillitis.se>
// SPDX-License-Identifier: BSD-2-Clause

#ifndef NAME_VERSION_H
#define NAME_VERSION_H

#include <stdint.h>
#define FW_VERSION 6

void print_hw_version(void);
void serialize_fw_name_version(uint8_t *buf);

#endif
