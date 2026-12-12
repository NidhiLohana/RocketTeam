/*
 * flash.h
 *
 *  Created on: Dec 7, 2026
 *      Author: ahaan
 */

#ifndef SRC_FLASH_H_
#define SRC_FLASH_H_

typedef struct
{
    QSPI_HandleTypeDef* hqspi;

    volatile _Bool read_done; //Reading from memory addresses of the Flash chip
    volatile _Bool wel;
    volatile _Bool checked_wel; //Reading the status register for whether Write Enable value has been read
    uint8_t status;
    volatile _Bool wip;
} Flash_HandleTypeDef;

extern volatile Flash_HandleTypeDef* flashy;
#endif /* SRC_FLASH_H_ */
