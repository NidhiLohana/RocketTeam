/*
 * flash.c
 *
 *  Created on: Dec 7, 2026
 *      Author: ahaan
 */
#include "main.h"
#include "flash.h"

#define FLASH_CMD_WRITE_ENABLE  	0x06
#define FLASH_CMD_READ_STATUS1  	0x05
#define FLASH_CMD_BLOCK_ERASE_64K   0xD8
#define FLASH_CMD_READ				0x03
#define FLASH_CMD_QUAD_PAGE_PROGRAM  0x32
#define FLASH_CMD_CLEAR				0xC7

#define FLASH_WIP_MASK       		0x01 //Write in progress mask
#define FLASH_WEL_MASK				0x02 //Write enable mask

#define FLASH_BLOCK_SIZE          	65536U
#define FLASH_PAGE_SIZE         	256U


volatile Flash_HandleTypeDef* flashy;

uint8_t Flash_Write_Enable(Flash_HandleTypeDef *flashy) //Note: Does not set WIP
{
    if(!(flashy->checked_wel)) //wel has not been updated yet
    {
    	return 0;
    }
	if(flashy->wel) //wel is 1 alr
    {
    	return 3;
    }
	QSPI_CommandTypeDef cmd = {0};

    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = FLASH_CMD_WRITE_ENABLE;

    cmd.AddressMode = QSPI_ADDRESS_NONE;

    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;

    cmd.DataMode = QSPI_DATA_NONE;

    cmd.DummyCycles = 0;

    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;


    if(HAL_QSPI_Command(
        flashy->hqspi,
        &cmd,
        HAL_QSPI_TIMEOUT_DEFAULT_VALUE
    ) != HAL_OK)
    {
    	return 1;
    }

    return 2;
}
uint8_t Flash_Read(Flash_HandleTypeDef *flashy, uint32_t address, uint32_t length, uint8_t* p_data)
{
	if(!(flashy->read_done))
	{
		return 0;
	}
    QSPI_CommandTypeDef cmd = {0};

    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = FLASH_CMD_READ;

    cmd.AddressMode = QSPI_ADDRESS_1_LINE;
    cmd.AddressSize = QSPI_ADDRESS_24_BITS;
    cmd.Address = address;

    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;

    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = length;

    cmd.DummyCycles = 0;

    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(
    		flashy->hqspi,
			&cmd,
			HAL_QSPI_TIMEOUT_DEFAULT_VALUE
			) != HAL_OK)
    {
    	return 1;
    }
    flashy->read_done = 0;
    HAL_QSPI_Receive_IT(flashy->hqspi, p_data);
    return 2;
}
//0 indicates previous return is not done; 1 indicates not able to send the command; 2 indicates receiving has begun.

uint8_t Flash_Check_WriteEnable(Flash_HandleTypeDef *flashy)
{
	flashy->checked_wel = 0;
	QSPI_CommandTypeDef cmd = {0};
    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = FLASH_CMD_READ_STATUS1;

    cmd.AddressMode = QSPI_ADDRESS_NONE;

    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;

    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = 1;

    cmd.DummyCycles = 0;

    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(
    		flashy->hqspi,
			&cmd,
			HAL_QSPI_TIMEOUT_DEFAULT_VALUE
			) != HAL_OK)
    {
    	return 1;
    }

    HAL_QSPI_Receive_IT(flashy->hqspi, &(flashy->status));
    return 2;
}

uint8_t Flash_WritePage(Flash_HandleTypeDef *flashy)
{
}

uint8_t Flash_Clear(Flash_HandleTypeDef *flashy) //Not including WIP condition separately here. If WIP is 0 when conducting an erase cycle, error code 2 will return.
{
	if(!(flashy->checked_wel))
	{
		return 0;
	}
	if(!(flashy->wel))
	{
		return 1;
	}
	QSPI_CommandTypeDef cmd = {0};

    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = FLASH_CMD_CLEAR;

    cmd.AddressMode = QSPI_ADDRESS_NONE;

    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;

    cmd.DataMode = QSPI_DATA_NONE;

    cmd.DummyCycles = 0;

    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    if(HAL_QSPI_Command(flashy->hqspi, &cmd,
                     HAL_QSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
    	return 2;
    }
    return 3;
}

