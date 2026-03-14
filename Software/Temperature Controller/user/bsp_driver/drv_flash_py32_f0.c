#include "drv_flash_py32_f0.h"

int py32_flash_erase(uint32_t addr, uint32_t size)
{
    HAL_FLASH_Unlock();
    uint32_t PAGEError = 0;
    FLASH_EraseInitTypeDef EraseInitStruct = {0};

    EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGEERASE;         /* Page Erase */
    EraseInitStruct.PageAddress = addr;                            /* Erase Start Address */
    EraseInitStruct.NbPages = size / FLASH_PAGE_SIZE;              /* Erase Page Number */
		if(EraseInitStruct.NbPages == 0)
			EraseInitStruct.NbPages = 1;
    if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK) /* Page Erase */
    {
        APP_ErrorHandler();
    }
    HAL_FLASH_Lock();
    return 0;
}

int py32_flash_write(uint32_t addr, uint8_t *data, uint32_t size)
{
    HAL_FLASH_Unlock();
    uint32_t flash_program_start = addr;        /* flash program start address */
    uint32_t flash_program_end = (addr + size); /* flash program end address */
    uint32_t *src = (uint32_t *)data;           /* Program data */

    while (flash_program_start < flash_program_end)
    {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_PAGE, flash_program_start, src) == HAL_OK) /* Program */
        {
            flash_program_start += FLASH_PAGE_SIZE; /* flash Start point first page */
            src += FLASH_PAGE_SIZE / 4;             /* Update data point */
        }
    }
    HAL_FLASH_Lock();
    return 0;
}

int py32_flash_read(uint32_t addr, uint8_t *data, uint32_t size)
{
    for (uint32_t i = 0; i < size; i++)
    {
        data[i] = *(__IO uint8_t *)(addr + i);
    }
    return 0;
}