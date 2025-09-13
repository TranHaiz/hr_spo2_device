/**
 * @file       drv_rc522.h
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-10
 * @author     Thanh Le
 * @author     Dai Tran
 *
 * @brief      C header file of driver layer for RFID-RC522 module
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __DRV_RC522_H
#define __DRV_RC522_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdint.h>
#include <stdio.h>

/* Public defines ----------------------------------------------------- */
#define	uchar	unsigned char
#define	uint	unsigned int

// Maximum length of the array
#define MAX_LEN 16

// MFRC522 commands. Described in chapter 10 of the datasheet.
#define RC522_COMMAND_PCD_IDLE              0x00               // no action, cancels current command execution
#define RC522_COMMAND_PCD_AUTHENT           0x0E               // performs the MIFARE standard authentication as a reader
#define RC522_COMMAND_PCD_RECEIVE           0x08               // activates the receiver circuits
#define RC522_COMMAND_PCD_TRANSMIT          0x04               // transmits data from the FIFO buffer
#define RC522_COMMAND_PCD_TRANSCEIVE        0x0C               // transmits data from FIFO buffer to antenna and automatically activates the receiver after transmission
#define RC522_COMMAND_PCD_RESETPHASE        0x0F               // resets the MFRC522
#define RC522_COMMAND_PCD_CALCCRC           0x03               // activates the CRC coprocessor or performs a self-test

// Commands sent to the PICC.
#define RC522_COMMAND_PICC_REQIDL           0x26               // REQuest command, Type A. Invites PICCs in state IDLE to go to READY and prepare for anticollision or selection. 7 bit frame.
#define RC522_COMMAND_PICC_REQALL           0x52               // Wake-UP command, Type A. Invites PICCs in state IDLE and HALT to go to READY(*) and prepare for anticollision or selection. 7 bit frame.
#define RC522_COMMAND_PICC_ANTICOLL         0x93               // Anti collision/Select, Cascade Level 1
#define RC522_COMMAND_PICC_SElECTTAG        0x93               // Anti collision/Select, Cascade Level 2
#define RC522_COMMAND_PICC_AUTHENT1A        0x60               // Perform authentication with Key A
#define RC522_COMMAND_PICC_AUTHENT1B        0x61               // Perform authentication with Key B
#define RC522_COMMAND_PICC_READ             0x30               // Reads one 16 byte block from the authenticated sector of the PICC. Also used for MIFARE Ultralight.
#define RC522_COMMAND_PICC_WRITE            0xA0               // Writes one 16 byte block to the authenticated sector of the PICC. Called "COMPATIBILITY WRITE" for MIFARE Ultralight.
#define RC522_COMMAND_PICC_DECREMENT        0xC0               // Decrements the contents of a block and stores the result in the internal data register.
#define RC522_COMMAND_PICC_INCREMENT        0xC1               // Increments the contents of a block and stores the result in the internal data register
#define RC522_COMMAND_PICC_RESTORE          0xC2               // Reads the contents of a block into the internal data register.
#define RC522_COMMAND_PICC_TRANSFER         0xB0               // Writes the contents of the internal data register to a block.
#define RC522_COMMAND_PICC_HALT             0x50               // HaLT command, Type A. Instructs an ACTIVE PICC to go to state HALT.


// Success or error code is returned when communication
#define RC522_STATUS_OK                 0
#define RC522_STATUS_NOTAGERR           1
#define RC522_STATUS_ERR                2


// MFRC522 registers. Described in chapter 9 of the datasheet.
// Page 0: Command and Status
#define     RC522_REG_RESERVED00         0x00
#define     RC522_REG_COMMAND            0x01
#define     RC522_REG_COMIEN             0x02
#define     RC522_REG_DIVIEN             0x03
#define     RC522_REG_COMIRQ             0x04
#define     RC522_REG_DIVIRQ             0x05
#define     RC522_REG_ERROR              0x06
#define     RC522_REG_STATUS1            0x07
#define     RC522_REG_STATUS2            0x08
#define     RC522_REG_FIFODATA           0x09
#define     RC522_REG_FIFOLEVEL          0x0A
#define     RC522_REG_WATERLEVEL         0x0B
#define     RC522_REG_CONTROL            0x0C
#define     RC522_REG_BITFRAMING         0x0D
#define     RC522_REG_COLL               0x0E
#define     RC522_REG_RESERVED01         0x0F
// Page 1: Command
#define     RC522_REG_RESERVED10         0x10
#define     RC522_REG_MODE               0x11
#define     RC522_REG_TXMODE             0x12
#define     RC522_REG_RXMODE             0x13
#define     RC522_REG_TXCONTROL          0x14
#define     RC522_REG_TXAUTO             0x15
#define     RC522_REG_TXSEL              0x16
#define     RC522_REG_RXSEL              0x17
#define     RC522_REG_RXTHRESHOLD        0x18
#define     RC522_REG_DEMOD              0x19
#define     RC522_REG_RESERVED11         0x1A
#define     RC522_REG_RESERVED12         0x1B
#define     RC522_REG_MIFARE             0x1C
#define     RC522_REG_RESERVED13         0x1D
#define     RC522_REG_RESERVED14         0x1E
#define     RC522_REG_SERIALSPEED        0x1F
// Page 2: Configuration
#define     RC522_REG_RESERVED20         0x20
#define     RC522_REG_CRCRESULTH         0x21
#define     RC522_REG_CRCRESULTL         0x22
#define     RC522_REG_RESERVED21         0x23
#define     RC522_REG_MODWIDTH           0x24
#define     RC522_REG_RESERVED22         0x25
#define     RC522_REG_RFCFG              0x26
#define     RC522_REG_GSN                0x27
#define     RC522_REG_CWGSP              0x28
#define     RC522_REG_MODGSP             0x29
#define     RC522_REG_TMODE              0x2A
#define     RC522_REG_TPRESCALER         0x2B
#define     RC522_REG_TRELOADH           0x2C
#define     RC522_REG_TRELOADL           0x2D
#define     RC522_REG_TCOUNTERVALUEH     0x2E
#define     RC522_REG_TCOUNTERVALUEL     0x2F
//Page 3: Test Registers
#define     RC522_REG_RESERVED30         0x30
#define     RC522_REG_TESTSEL1           0x31
#define     RC522_REG_TESTSEL2           0x32
#define     RC522_REG_TESTPINEN          0x33
#define     RC522_REG_TESTPINVALUE       0x34
#define     RC522_REG_TESTBUS            0x35
#define     RC522_REG_AUTOTEST           0x36
#define     RC522_REG_VERSION            0x37
#define     RC522_REG_ANALOGTEST         0x38
#define     RC522_REG_TESTDAC1           0x39
#define     RC522_REG_TESTDAC2           0x3A
#define     RC522_REG_TESTADC            0x3B
#define     RC522_REG_RESERVED31         0x3C
#define     RC522_REG_RESERVED32         0x3D
#define     RC522_REG_RESERVED33         0x3E
#define     RC522_REG_RESERVED34         0x3F
/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Alias for STM32 HAL I2C handle
 */
typedef SPI_HandleTypeDef spi_handle;

/**
 * @brief Structure holding hardware configuration for RC522 driver.
 *
 * This structure stores the necessary information to interface with
 * the RC522 RFID module, including SPI handle, chip-select (CS) pin,
 * and reset (RST) pin configuration.
 */
typedef struct
{
  spi_handle *hspi;              /**< Pointer to the SPI handle used for RC522 communication */
  GPIO_TypeDef *port_cs;         /**< GPIO port connected to RC522 chip-select (CS/SDA) pin */
  GPIO_TypeDef *port_rst;        /**< GPIO port connected to RC522 reset (RST) pin */
  uint16_t pin_cs;               /**< GPIO pin number for chip-select (CS/SDA) */
  uint16_t pin_rst;              /**< GPIO pin number for reset (RST) */
}
drv_rc522_info_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */

/**
 * @name   drv_rc522_spi_transfer
 * @brief  A common function used by Write_MFRC522 and Read_MFRC522
 *
 * @param[in]   rc     Pointer to the RC522 driver configuration structure
 * @param[in]   data   The value to be written
 *
 * @return
 *  - a byte of data read from the module
 */
uint8_t drv_rc522_spi_transfer(drv_rc522_info_t *rc, uchar data);

/**
 * @name   drv_write_rc522
 * @brief  Write a byte of data to a certain MFRC522 register
 *
 * @param[in]   rc     Pointer to the RC522 driver configuration structure
 * @param[in]   addr   Register address
 * @param[in]   val    The value to be written
 *
 */
void drv_write_rc522(drv_rc522_info_t *rc, uchar addr, uchar val);

/**
 * @name   drv_read_rc522
 * @brief  Read a byte of data from a certain MFRC522 register
 *
 * @param[in]   rc     Pointer to the RC522 driver configuration structure
 * @param[in]   addr   Register address
 *
 * @return
 *  - Byte of data read from module
 */
uchar drv_read_rc522(drv_rc522_info_t *rc, uchar addr);

/**
 * @name   drv_set_bit_mask
 * @brief  Set RC522 register bit
 *
 * @param[in]   rc    Pointer to the RC522 driver configuration structure
 * @param[in]   reg   Register address
 * @param[in]   mask  Set value
 *
 */
void drv_set_bit_mask(drv_rc522_info_t *rc, uchar reg, uchar mask);

/**
 * @name   drv_clear_bit_mask
 * @brief  Clear RC522 register bit
 *
 * @param[in]   rc    Pointer to the RC522 driver configuration structure
 * @param[in]   reg   Register address
 * @param[in]   mask  Clear bit value
 *
 */
void drv_clear_bit_mask(drv_rc522_info_t *rc, uchar reg, uchar mask);

/**
 * @name   drv_antenna_on
 * @brief  Turn on antennas
 *
 * @param[in]   rc    Pointer to the RC522 driver configuration structure
 *
 * @attention    Each time you start or shut down the natural barrier between the transmitter should be at least 1ms interval
 *
 */
void drv_antenna_on(drv_rc522_info_t *rc);

/**
 * @name   drv_antenna_off
 * @brief  Turn off antennas
 *
 * @param[in]   rc    Pointer to the RC522 driver configuration structure
 *
 * @attention    Each time you start or shut down the natural barrier between the transmitter should be at least 1ms interval
 *
 */
void drv_antenna_off(drv_rc522_info_t *rc);

/**
 * @name   drv_rc522_init
 * @brief  Initialize RC522
 *
 * @param[in]   rc    Pointer to the RC522 driver configuration structure
 *
 */
void drv_rc522_init(drv_rc522_info_t *rc,
                    spi_handle *hspi,
                    GPIO_TypeDef *port_cs,
                    GPIO_TypeDef *port_rst,
                    uint16_t pin_cs,
                    uint16_t pin_rst);

/**
 * @name   drv_rc522_reset
 * @brief  Reset RC522
 *
 * @param[in]   rc    Pointer to the RC522 driver configuration structure
 *
 */
void drv_rc522_reset(drv_rc522_info_t *rc);

/**
 * @name   drv_rc522_to_card
 * @brief  RC522 and ISO14443 card communication
 *
 * @param[in]   rc        Pointer to the RC522 driver configuration structure
 * @param[in]   command   Find card way
 * @param[in]   send_data  RC522 sent to the card by the data
 * @param[in]   send_len   Length of data sent
 * @param[in]   back_data  Received the card returns data,
 * @param[in]   back_len   Return data bit length
 *
 *
 * @return
 *  - 0: RC522_STATUS_OK
 *  - 1: RC522_STATUS_NOTAGERR
 *  - 2: RC522_STATUS_ERR
 */
uchar drv_rc522_to_card(drv_rc522_info_t *rc,
                        uchar command,
                        uchar *send_data,
                        uchar send_len,
                        uchar *back_data,
                        uint *back_len);

/**
 * @name   drv_rc522_request
 * @brief  Find cards, read the card type number
 *
 * @param[in]   rc         Pointer to the RC522 driver configuration structure
 * @param[in]   req_mode   Find card way
 * @param[in]   tag_type   Return card type
 *                         0x4400 = Mifare_UltraLight
 *                				 0x0400 = Mifare_One(S50)
 *                				 0x0200 = Mifare_One(S70)
 *                				 0x0800 = Mifare_Pro(X)
 *                				 0x4403 = Mifare_DESFire
 *
 * @return
 *  - 0: RC522_STATUS_OK
 *  - 1: RC522_STATUS_NOTAGERR
 *  - 2: RC522_STATUS_ERR
 */
uchar drv_rc522_request(drv_rc522_info_t *rc, uchar req_mode, uchar *tag_type);

/**
 * @name   drv_rc522_anticoll
 * @brief  Anti-collision detection, reading selected card serial number card
 *
 * @param[in]   rc        Pointer to the RC522 driver configuration structure
 * @param[in]   ser_num   Returns 4 bytes card serial number, the first 5 bytes for the checksum byte
 *
 * @return
 *  - 0: RC522_STATUS_OK
 *  - 1: RC522_STATUS_NOTAGERR
 *  - 2: RC522_STATUS_ERR
 */
uchar drv_rc522_anticoll(drv_rc522_info_t *rc, uchar *ser_num);

/**
 * @name   drv_rc522_select_tag
 * @brief  Election card, read the card memory capacity
 *
 * @param[in]   rc        Pointer to the RC522 driver configuration structure
 * @param[in]   ser_num   Incoming card serial number
 *
 * @return
 *  - Card capacity
 */
uchar drv_rc522_select_tag(drv_rc522_info_t *rc, uchar *ser_num);

/**
 * @name   drv_rc522_auth
 * @brief  Verify card password
 *
 * @param[in]   rc          Pointer to the RC522 driver configuration structure
 * @param[in]   auth_mode   Password Authentication Mode
 * 													0x60 = Authentication key A
														0x61 = Authentication Key B
 * @param[in]   block_addr  Block address
 * @param[in]   sector_key  Sector password
 * @param[in]   ser_num     Card serial number, 4-byte
 *
 * @return
 *  - 0: RC522_STATUS_OK
 *  - 1: RC522_STATUS_NOTAGERR
 *  - 2: RC522_STATUS_ERR
 */
uchar drv_rc522_auth(drv_rc522_info_t *rc, uchar auth_mode, uchar block_addr, uchar *sector_key, uchar *ser_num);

/**
 * @name   drv_rc522_write
 * @brief  Write block data
 *
 * @param[in]   rc           Pointer to the RC522 driver configuration structure
 * @param[in]   block_addr   Block address
 * @param[in]   write_data   To 16-byte data block write
 *
 * @attention None
 *
 * @return
 *  - 0: RC522_STATUS_OK
 *  - 1: RC522_STATUS_NOTAGERR
 *  - 2: RC522_STATUS_ERR
 */
uchar drv_rc522_write(drv_rc522_info_t *rc, uchar block_addr, uchar *write_data);

/**
 * @name   drv_rc522_read
 * @brief  Read block data
 *
 * @param[in]   rc          Pointer to the RC522 driver configuration structure
 * @param[in]   block_addr  Block address
 * @param[in]   recv_data   Read block data
 *
 * @return
 *  - 0: RC522_STATUS_OK
 *  - 1: RC522_STATUS_NOTAGERR
 *  - 2: RC522_STATUS_ERR
 */
uchar drv_rc522_read(drv_rc522_info_t *rc, uchar block_addr, uchar *recv_data);

/**
 * @name   drv_rc522_halt
 * @brief  Command card into hibernation
 *
 * @param[in]   rc        Pointer to the RC522 driver configuration structure
 *
 */
void drv_rc522_halt(drv_rc522_info_t *rc);

/**
 * @name   drv_calulate_crc
 * @brief  CRC calculation with MFRC522
 *
 * @param[in]   rc          Pointer to the RC522 driver configuration structure
 * @param[in]   p_in_data   To read the CRC data
 * @param[in]   len  		    The data length
 * @param[in]   p_out_data  CRC calculation results
 *
 */
void drv_calulate_crc(drv_rc522_info_t *rc, uchar *p_in_data, uchar len, uchar *p_out_data);

#endif // __DRV_RC522_H

/* End of file -------------------------------------------------------- */

