/**
 * @file main.c
 *
 * @brief Main source code for the Light_Detection (I2C) program.
 *
 * This file contains the main entry point for the Light_Detection (I2C) program.
 *
 * It establishes communication with the following peripheral using I2C to demonstrate light detection:
 *  - OPT3001 Ambient Light Sensor (TI BP-BASSENSORSMKII BoosterPack)
 *
 * The following Timer_A modules are used in this lab:
 *  - Timer_A0: Used to generate PWM signals that will be used to drive the DC motors
 *  - Timer_A1: Used to generate periodic interrupts at a specified rate (1 kHz)
 *
 * @author
 */

#include <stdint.h>
#include "msp.h"
#include <math.h>

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/OPT3001.h"

#define DEBUG_ACTIVE    1
#define LUX_THRESHOLD 5000
#define LUX_MAX       10000
#define MIN_DUTY_CYCLE 10
#define MAX_DUTY_CYCLE 70
OPT3001_Result Light;
static double lux = 0;
static uint16_t Duty_Cycle_Left = 3750;

void Sample_Light_Sensor();
void Controller_1();
void Timer_A1_Periodic_Task(void);

int main(void)
{
    Clock_Init48MHz();
    DisableInterrupts();
    LED1_Init();
    LED2_Init();
    Chasis_Board_LEDs_Init();
    EUSCI_A0_UART_Init_Printf();
    Timer_A1_Interrupt_Init(&Timer_A1_Periodic_Task, Timer_A1_INT_CCR0_VALUE);
    Motor_Init();
    EUSCI_B1_I2C_Init();
    OPT3001_Init();
    EnableInterrupts();

    while(1)
    {
        Sample_Light_Sensor();

#ifdef DEBUG_ACTIVE
        printf("\nLight Sensor Exponent: %d\n", Light.Exponent);
        printf("Light Sensor Mantissa: %d\n", Light.Result);
        printf("Light Sensor Lux: %f\n\n", lux);
        Clock_Delay1ms(100);
#endif
    }
}

void Controller_1()
{
    if(lux < LUX_THRESHOLD)
    {
        Motor_Stop();
        return;
    }

    uint16_t duty_cycle;

    if(lux >= LUX_MAX)
    {
        duty_cycle = MAX_DUTY_CYCLE;
    }
    else
    {
        double faction =
                (lux - LUX_THRESHOLD) / (LUX_MAX - LUX_THRESHOLD);

        duty_cycle = MIN_DUTY_CYCLE +
                (uint16_t)(fraction * (MAX_DUTY_CYCLE - MIN_DUTY_CYCLE));
    }

    Motor_Forward(duty_cycle, duty_cycle);
}

void Timer_A1_Periodic_Task(void)
{
    Controller_1();
}

void Sample_Light_Sensor()
{
    Light = OPT3001_Read_Light();
    lux = (0.01) * (pow(2, Light.Exponent)) * (Light.Result);
}
