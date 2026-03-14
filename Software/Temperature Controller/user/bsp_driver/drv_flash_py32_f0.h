#ifndef _DRV_FLASH_PY32_F0_H_
#define _DRV_FLASH_PY32_F0_H_

#include "main.h"

int py32_flash_erase(uint32_t addr, uint32_t size);
int py32_flash_write(uint32_t addr, uint8_t *data, uint32_t size);
int py32_flash_read(uint32_t addr, uint8_t *data, uint32_t size);

#endif
