/**
 * @file EUSCI_B1_I2C.c
 * @brief Source code for the EUSCI_B1_I2C driver.
 *
 * This file contains the function definitions for the EUSCI_B1_I2C driver.
 * The EUSCI_B1_I2C driver uses busy-wait implementation.
 *
 * @note This function assumes that the necessary pin configurations for I2C communication have been performed
 *       on the corresponding pins. The output from the pins will be observed using an oscilloscope.
 *       - P6.4 (SDA)
 *       - P6.5 (SCL)
 *
 * For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include "../inc/EUSCI_B1_I2C.h"

void EUSCI_B1_I2C_Init()
{
    //reset mode
    EUSCI_B1->CTLW0 |= 0x0001;
    //configure master and slave addresses to be 7 bits by clearing
    EUSCI_B1->CTLW0 &= ~0xC000;
    //single master need to clear bit 11
    EUSCI_B1->CTLW0 &= ~0x2000;
    //master mode set bit 11
    EUSCI_B1->CTLW0 |= 0x0800;
    //use I2C set bit 8
    EUSCI_B1->CTLW0 |= 0x0600;
    //synchronous mode set bit 8
    EUSCI_B1->CTLW0 |= 0x0100;
    //SMCLK as clock source write 11b bits 7 to 6
    EUSCI_B1->CTLW0 |= 0x00C0;
    //No  transmit the ACK condition in slave mode clear bit 5
    EUSCI_B1->CTLW0 &= ~0x0020;
    //operate in I2C master reciever mode clear bit 4
    EUSCI_B1->CTLW0 &= ~0x0010;
    //clear bit 3 since not used in this mode
    EUSCI_B1->CTLW0 &=  ~0x0008;
    //no stop condition in master mode clear bit 2
    EUSCI_B1->CTLW0 &= ~0x0004;
    //no start condition in master mode clear bit 1
    EUSCI_B1->CTLW1 &= ~0x01FF;
    //set I2C clock val to 30 to divide the SMCLK clock freq
    //from 12MHz to 400KHz
    //N = (clock freq/ (SCL freq) = (12,000,000/400,000)) = 30
    EUSCI_B1->BRW = 30;
    //config p6.4(SDA) and P6.5(SCL) pins to use primary function I2C
    //set bits 5 to 4 ins SEL0 and clear bits 5 to 4 in the SEL1
    P6->SEL0 |= 0x30;
    P6->SEL1 &= ~0x30;
    //all I2C interrupts disabled by clearing 14 to 0
    EUSCI_B1->CTLW0 &= ~0x0001;

}

void EUSCI_B1_I2C_Send_A_Byte(uint8_t slave_address, uint8_t data)
{
    //wait until not busy by checking bit 4
    while((EUSCI_B1->STATW & 0x0010) != 0);
    //assign the slave device addres to register
    EUSCI_B1->I2CSA = slave_address;
    //set bit 4 to be in master tranmiter mode then clear bit 2 so not stop condition
    //set bit 1 to generate start condition
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;
    //wait for interrupt flag is not pending check bit 1
    while((EUSCI_B1->IFG & 0x0002) == 0);
    //stor data in transmit buffer
    EUSCI_B1->TXBUF = data;
    //wait for interrupt flag check bit 1
    while((EUSCI_B1->IFG & 0x0002) == 0);
    //generate stop condition set bit 2
    EUSCI_B1->CTLW0 |= 0x0004;
    //ensure interrupt flag not set clear bit 1
    EUSCI_B1->IFG &= ~0x0002;

}

void EUSCI_B1_I2C_Send_Multiple_Bytes(uint8_t slave_address, uint8_t *data_buffer, uint32_t packet_length)
{
    while((EUSCI_B1->STATW & 0x0010) != 0);
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;
    for(int i = 0; i < packet_length; i++)
    {
        while((EUSCI_B1->IFG & 0x0002) == 0);
        EUSCI_B1->TXBUF = data_buffer[i];
    }
    while((EUSCI_B1->IFG & 0x0002) == 0);
    EUSCI_B1->CTLW0 |= 0x0004;
    EUSCI_B1->IFG &= ~0x0002;
}

uint8_t EUSCI_B1_I2C_Receive_A_Byte(uint8_t slave_address)
{
    while((EUSCI_B1->STATW & 0x0010) != 0);
    EUSCI_B1->CTLW0 |= 0x0001;
    EUSCI_B1->TBCNT |= 0x0001;
    EUSCI_B1->CTLW0 &= ~0x0001;
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 (EUSCI_B1->CTLW0 & ~0x0010) | 0x0006;
    while((EUSCI_B1->IFG & 0x0001) == 0);
    return ((uint8_t)(EUSCI_B1->RXBUF));
}

void EUSCI_B1_I2C_Receive_Multiple_Bytes(uint8_t slave_address, uint8_t *data_buffer, uint16_t packet_length)
{
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0002;
    for(int i = 0; i < packet_length; i++)
    {
        if(i == (packet_length - 1))
        {
            EUSCI_B1->CTLW0 |= 0x0004;
        }
        while((EUSCI_B1->IFG & 0x0001) == 0);
        data_buffer[i] = EUSCI_B1>RXBUF;
    }
    while((EUSCI_B1->CTLW0 & 0x0004) != 0);
}
