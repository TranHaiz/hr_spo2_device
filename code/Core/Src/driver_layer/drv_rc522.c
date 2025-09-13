/**
 * @file       drv_rc522.c
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-10
 * @author     Thanh Le
 * @author     Dai Tran
 *
 * @brief      C source file of driver layer for RFID-RC522 module
 *
 */

/* Includes ----------------------------------------------------------- */
#include "drv_rc522.h"

/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
uint8_t drv_rc522_spi_transfer(drv_rc522_info_t *rc, uchar data)
{
    uchar rx_data;
    // Transmit one byte and simultaneously receive one byte over SPI
    HAL_SPI_TransmitReceive(rc->hspi, &data, &rx_data, 1, 100);

    // Return the received byte
    return rx_data;
}

void drv_write_rc522(drv_rc522_info_t *rc, uchar addr, uchar val)
{
    // Pull CS low to start communication
    HAL_GPIO_WritePin(rc->port_cs, rc->pin_cs, GPIO_PIN_RESET);

    // Send register address (write mode: last bit = 0)
    drv_rc522_spi_transfer(rc, (addr << 1) & 0x7E);

    // Send the data to be written
    drv_rc522_spi_transfer(rc, val);

    // Pull CS high to end communication
    HAL_GPIO_WritePin(rc->port_cs, rc->pin_cs, GPIO_PIN_SET);
}

uchar drv_read_rc522(drv_rc522_info_t *rc, uchar addr)
{
    uchar val;

    // Pull CS low to start communication
    HAL_GPIO_WritePin(rc->port_cs, rc->pin_cs, GPIO_PIN_RESET);

    // Send register address (read mode: last bit = 1)
    drv_rc522_spi_transfer(rc, ((addr << 1) & 0x7E) | 0x80);

    // Receive the register value (dummy write 0x00)
    val = drv_rc522_spi_transfer(rc, 0x00);

    // Pull CS high to end communication
    HAL_GPIO_WritePin(rc->port_cs, rc->pin_cs, GPIO_PIN_SET);

    return val;
}



void drv_set_bit_mask(drv_rc522_info_t *rc, uchar reg, uchar mask)
{
  uchar tmp;
  tmp = drv_read_rc522(rc, reg);                 // read current register value
  drv_write_rc522(rc, reg, tmp | mask);          // set bits defined by mask
}

void drv_clear_bit_mask(drv_rc522_info_t *rc, uchar reg, uchar mask)
{
  uchar tmp;
  tmp = drv_read_rc522(rc, reg);                 // read current register value
  drv_write_rc522(rc, reg, tmp & (~mask));       // clear bits defined by mask
} 

void drv_antenna_on(drv_rc522_info_t *rc)
{
  drv_read_rc522(rc, RC522_REG_TXCONTROL);       // read TX control register
  drv_set_bit_mask(rc, RC522_REG_TXCONTROL, 0x03); // set bit mask to enable antenna
}

void drv_antenna_off(drv_rc522_info_t *rc)
{
  drv_clear_bit_mask(rc, RC522_REG_TXCONTROL, 0x03); // clear bit mask to disable antenna
}

void drv_rc522_reset(drv_rc522_info_t *rc)
{
  drv_write_rc522(rc, RC522_REG_COMMAND, RC522_COMMAND_PCD_RESETPHASE); // issue soft reset
}

void drv_rc522_init(drv_rc522_info_t *rc,
                    spi_handle *hspi,
                    GPIO_TypeDef *port_cs,
                    GPIO_TypeDef *port_rst,
                    uint16_t pin_cs,
                    uint16_t pin_rst)
{
  // Save SPI handle and GPIO configuration
  rc->hspi = hspi;
  rc->port_cs = port_cs;
  rc->port_rst = port_rst;
  rc->pin_cs = pin_cs;
  rc->pin_rst = pin_rst;

  HAL_GPIO_WritePin(rc->port_cs, rc->pin_cs, GPIO_PIN_SET);   // CS HIGH (inactive)
  HAL_GPIO_WritePin(rc->port_rst, rc->pin_rst, GPIO_PIN_SET); // RST HIGH (inactive)
  drv_rc522_reset(rc);                                        // reset RC522

  // Configure timer for ~24ms timeout
  drv_write_rc522(rc, RC522_REG_TMODE, 0x8D);       // auto mode, f(Timer)=6.78MHz/TPrescaler
  drv_write_rc522(rc, RC522_REG_TPRESCALER, 0x3E);  // set prescaler
  drv_write_rc522(rc, RC522_REG_TRELOADL, 30);      // reload low byte
  drv_write_rc522(rc, RC522_REG_TRELOADH, 0);       // reload high byte

  drv_write_rc522(rc, RC522_REG_TXAUTO, 0x40);      // 100% ASK modulation
  drv_write_rc522(rc, RC522_REG_MODE, 0x3D);        // CRC initial value 0x6363

  drv_antenna_on(rc);                               // enable antenna
}



uchar drv_rc522_to_card(drv_rc522_info_t *rc,
                        uchar command,
                        uchar *send_data,
                        uchar send_len,
                        uchar *back_data,
                        uint *back_len)
{
  uchar status = RC522_STATUS_ERR;
  uchar irq_en = 0x00;
  uchar wait_irq = 0x00;
  uchar last_bits;
  uchar n;
  uint i;

  // Select interrupt sources and expected IRQ flag based on command
  switch (command)
  {
  case RC522_COMMAND_PCD_AUTHENT:        // Authentication command
  {
    irq_en = 0x12;
    wait_irq = 0x10;
    break;
  }
  case RC522_COMMAND_PCD_TRANSCEIVE:     // Transmit/receive command
  {
    irq_en = 0x77;
    wait_irq = 0x30;
    break;
  }
  default:
    break;
  }

  // Enable interrupts and set interrupt mask
  drv_write_rc522(rc, RC522_REG_COMIEN, irq_en | 0x80);
  drv_clear_bit_mask(rc, RC522_REG_COMIRQ, 0x80);        // Clear interrupt request bits
  drv_set_bit_mask(rc, RC522_REG_FIFOLEVEL, 0x80);       // Flush FIFO buffer

  drv_write_rc522(rc, RC522_REG_COMMAND, RC522_COMMAND_PCD_IDLE); // Cancel any active command

  // Load data into FIFO for transmission
  for (i = 0; i < send_len; i++)
  {
    drv_write_rc522(rc, RC522_REG_FIFODATA, send_data[i]);
  }

  // Execute the command
  drv_write_rc522(rc, RC522_REG_COMMAND, command);
  if (command == RC522_COMMAND_PCD_TRANSCEIVE)
  {
    drv_set_bit_mask(rc, RC522_REG_BITFRAMING, 0x80);    // Start sending data
  }

  // Wait until transmission/reception completes or timeout expires
  i = 2000;   // Timeout loop (~25 ms for M1 card)
  do
  {
    n = drv_read_rc522(rc, RC522_REG_COMIRQ);            // Read interrupt flags
    i--;
  }
  while ((i != 0) && !(n & 0x01) && !(n & wait_irq));    // Exit if idle or expected IRQ

  drv_clear_bit_mask(rc, RC522_REG_BITFRAMING, 0x80);    // Stop sending

  // Check if command completed without timeout
  if (i != 0)
  {
    // Check for errors (buffer overflow, collision, CRC, protocol)
    if (!(drv_read_rc522(rc, RC522_REG_ERROR) & 0x1B))
    {
      status = RC522_STATUS_OK;

      // No tag error if the required IRQ bit is set
      if (n & irq_en & 0x01)
      {
        status = RC522_STATUS_NOTAGERR;
      }

      // If command was TRANSCEIVE, read response from FIFO
      if (command == RC522_COMMAND_PCD_TRANSCEIVE)
      {
        n = drv_read_rc522(rc, RC522_REG_FIFOLEVEL);     // Number of bytes in FIFO
        last_bits = drv_read_rc522(rc, RC522_REG_CONTROL) & 0x07;
        if (last_bits)
        {
          *back_len = (n - 1) * 8 + last_bits;           // Calculate total bits received
        }
        else
        {
          *back_len = n * 8;
        }

        if (n == 0)
        {
          n = 1;
        }
        if (n > MAX_LEN)
        {
          n = MAX_LEN;
        }

        // Read received data from FIFO
        for (i = 0; i < n; i++)
        {
          back_data[i] = drv_read_rc522(rc, RC522_REG_FIFODATA);
        }
      }
    }
    else
    {
      status = RC522_STATUS_ERR;   // Error detected
    }
  }

  return status;
}


uchar drv_rc522_request(drv_rc522_info_t *rc, uchar req_mode, uchar *tag_type)
{
  uchar status;
  uint back_bits;                  // Number of received bits

  drv_write_rc522(rc, RC522_REG_BITFRAMING, 0x07); // TxLastBits = 7 (only send 7 bits)

  tag_type[0] = req_mode;          // Set request mode (e.g., idle or all cards)
  status = drv_rc522_to_card(rc,
                             RC522_COMMAND_PCD_TRANSCEIVE,
                             tag_type,
                             1,
                             tag_type,
                             &back_bits);

  // Expect 0x10 bits response (ATQA)
  if ((status != RC522_STATUS_OK) || (back_bits != 0x10))
  {
    status = RC522_STATUS_ERR;
  }
   
  return status;
}

uchar drv_rc522_anticoll(drv_rc522_info_t *rc, uchar *ser_num)
{
  uchar status;
  uchar i;
  uchar ser_num_check = 0;
  uint un_len;

  drv_write_rc522(rc, RC522_REG_BITFRAMING, 0x00); // Reset BitFramingReg

  ser_num[0] = RC522_COMMAND_PICC_ANTICOLL;  // Anticollision command
  ser_num[1] = 0x20;                         // NVB = 0x20
  status = drv_rc522_to_card(rc,
                             RC522_COMMAND_PCD_TRANSCEIVE,
                             ser_num,
                             2,
                             ser_num,
                             &un_len);

  if (status == RC522_STATUS_OK)
  {
    // Verify checksum: XOR of first 4 bytes must equal 5th byte
    for (i = 0; i < 4; i++)
    {
      ser_num_check ^= ser_num[i];
    }
    if (ser_num_check != ser_num[i])
    {
      status = RC522_STATUS_ERR;
    }
  }
  return status;
}

void drv_calulate_crc(drv_rc522_info_t *rc, uchar *p_in_data, uchar len, uchar *p_out_data)
{
  uchar i, n;

  drv_clear_bit_mask(rc, RC522_REG_DIVIRQ, 0x04);  // Clear CRC interrupt flag
  drv_set_bit_mask(rc, RC522_REG_FIFOLEVEL, 0x80); // Flush FIFO buffer

  // Write data to FIFO
  for (i = 0; i < len; i++)
  {
    drv_write_rc522(rc, RC522_REG_FIFODATA, *(p_in_data+i));
  }
  drv_write_rc522(rc, RC522_REG_COMMAND, RC522_COMMAND_PCD_CALCCRC); // Start CRC calculation

  // Wait for CRC calculation to finish
  i = 0xFF;
  do
  {
    n = drv_read_rc522(rc, RC522_REG_DIVIRQ);
    i--;
  }
  while ((i != 0) && !(n & 0x04)); // Wait until CRC interrupt is set

  // Read CRC result
  p_out_data[0] = drv_read_rc522(rc, RC522_REG_CRCRESULTL);
  p_out_data[1] = drv_read_rc522(rc, RC522_REG_CRCRESULTH);
}

uchar drv_rc522_select_tag(drv_rc522_info_t *rc, uchar *ser_num)
{
  uchar i;
  uchar status;
  uchar size;
  uint recv_bits;
  uchar buffer[9];

  // Prepare SELECT command
  buffer[0] = RC522_COMMAND_PICC_SElECTTAG;
  buffer[1] = 0x70;                    // NVB = 0x70 (full UID)
  for (i = 0; i < 5; i++)
  {
    buffer[i+2] = *(ser_num+i);        // Copy UID
  }
  drv_calulate_crc(rc, buffer, 7, &buffer[7]); // Append CRC

  status = drv_rc522_to_card(rc,
                             RC522_COMMAND_PCD_TRANSCEIVE,
                             buffer,
                             9,
                             buffer,
                             &recv_bits);

  // Expect 0x18 bits response (SAK)
  if ((status == RC522_STATUS_OK) && (recv_bits == 0x18))
  {
    size = buffer[0];  // Card capacity
  }
  else
  {
    size = 0;
  }

  return size;
}

uchar drv_rc522_auth(drv_rc522_info_t *rc,
                     uchar auth_mode,
                     uchar block_addr,
                     uchar *sector_key,
                     uchar *ser_num)
{
  uchar status;
  uint recv_bits;
  uchar i;
  uchar buff[12];

  // Prepare AUTH command: [mode][block addr][6-byte key][4-byte UID]
  buff[0] = auth_mode;
  buff[1] = block_addr;
  for (i = 0; i < 6; i++)
  {
    buff[i+2] = *(sector_key+i);  // Key A or B
  }
  for (i = 0; i < 4; i++)
  {
    buff[i+8] = *(ser_num+i);     // UID (first 4 bytes)
  }

  status = drv_rc522_to_card(rc,
                             RC522_COMMAND_PCD_AUTHENT,
                             buff,
                             12,
                             buff,
                             &recv_bits);

  // Check if authentication succeeded
  if ((status != RC522_STATUS_OK) ||
      (!(drv_read_rc522(rc, RC522_REG_STATUS2) & 0x08)))
  {
    status = RC522_STATUS_ERR;
  }

  return status;
}


uchar drv_rc522_read(drv_rc522_info_t *rc, uchar block_addr, uchar *recv_data)
{
  uchar status;
  uint un_len;

  recv_data[0] = RC522_COMMAND_PICC_READ;        // Read command
  recv_data[1] = block_addr;                     // Target block address
  drv_calulate_crc(rc, recv_data, 2, &recv_data[2]); // Append CRC

  // Send command to card
  status = drv_rc522_to_card(rc,
                             RC522_COMMAND_PCD_TRANSCEIVE,
                             recv_data,
                             4,
                             recv_data,
                             &un_len);

  // Expect 16 bytes (128 bits) + CRC = 0x90 bits
  if ((status != RC522_STATUS_OK) || (un_len != 0x90))
  {
    status = RC522_STATUS_ERR;
  }

  return status;
}

uchar drv_rc522_write(drv_rc522_info_t *rc, uchar block_addr, uchar *write_data)
{
  uchar status;
  uint recv_bits;
  uchar i;
  uchar buff[18];

  buff[0] = RC522_COMMAND_PICC_WRITE;            // Write command
  buff[1] = block_addr;                          // Target block address
  drv_calulate_crc(rc, buff, 2, &buff[2]);       // Append CRC

  // Send write command
  status = drv_rc522_to_card(rc,
                             RC522_COMMAND_PCD_TRANSCEIVE,
                             buff,
                             4,
                             buff,
                             &recv_bits);

  // Card must respond with ACK (4 bits = 0x0A)
  if ((status != RC522_STATUS_OK) || (recv_bits != 4) || ((buff[0] & 0x0F) != 0x0A))
  {
    status = RC522_STATUS_ERR;
  }

  if (status == RC522_STATUS_OK)
  {
    // Write 16 bytes of data
    for (i = 0; i < 16; i++)
    {
      buff[i] = *(write_data+i);
    }
    drv_calulate_crc(rc, buff, 16, &buff[16]); // Append CRC

    // Send data + CRC
    status = drv_rc522_to_card(rc,
                               RC522_COMMAND_PCD_TRANSCEIVE,
                               buff,
                               18,
                               buff,
                               &recv_bits);
    
    // Card must ACK again
    if ((status != RC522_STATUS_OK) || (recv_bits != 4) || ((buff[0] & 0x0F) != 0x0A))
    {   
      status = RC522_STATUS_ERR;
    }
  }

  return status;
}

void drv_rc522_halt(drv_rc522_info_t *rc)
{
  uint un_len;
  uchar buff[4];

  buff[0] = RC522_COMMAND_PICC_HALT;    // HALT command
  buff[1] = 0;                          // Followed by 0x00
  drv_calulate_crc(rc, buff, 2, &buff[2]); // Append CRC
 
  // Send HALT command (no response expected)
  drv_rc522_to_card(rc,
                    RC522_COMMAND_PCD_TRANSCEIVE,
                    buff,
                    4,
                    buff,
                    &un_len);
}
/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */

