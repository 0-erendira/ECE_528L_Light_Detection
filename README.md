# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Light Detection (I2C)
The Light Detection (I2C) lab interfaces with the following:
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* OPT3001 Ambient Light Sensor - TI BP-BASSENSORSMKII BoosterPack - [Product Link](https://www.ti.com/tool/BP-BASSENSORSMKII)

# Pre-Lab Assignment

## 1) What is lux? What formula is used to calculate the lux measured by the OPT3001 Ambient Light Sensor? Refer to the OPT3001 Datasheet in the Result Register section (7.6.1.1.1).

Lux measures illuminance or how much visible light falls on a given area. One lux equals one lumen per square meter.

Formula:     lux = 0.01 x 2^E x R

(where E is the exponent field and R is the result field from the OPT3001 reading).

## 2)What possible I2C addresses can be used by the OPT3001 Ambient Light Sensor? In a table, list the addresses in hexadecimal format and provide each pin connection. Refer to the OPT3001 Datasheet in the Serial Bus Address section (7.3.4.1).

| 7-bit address | ADDR pin connection |
| ------------- | ------------------- |
| 0x44          | GND                 |
| 0x45          | VDD                 |
| 0x46          | SDA                 |
| 0x47          | SCL                 |

## 3)What is a struct in C? What can it be used for? Provide an example of using a struct by writing a short program that defines a struct with two int members. Initialize the members of the struct with any values of your choice and print their values.

A struct in C is a type that groups related values under one name. It can be used to keep information that belongs together.

```c
#include <stdio.h>

struct values {
    int one;
    int two;
};

int main(void){
    struct values values = {1, 2};
    printf(“first = %d\n”, values.one);
    printf(“first = %d\n”, values.two);
    return 0;
}
```

# Post-Lab Assignment

## 1) What would happen to the shape of the SCL and SDA signals if the values of the pull-up resistors were significantly increased?

If the pull-up resistance were significantly increased the SCL and SDA signals would rise more slowly and have less-steep rising edges. If the lines rise too slowly for the I2C clock speed devices may read them incorrectly and communication errors can occur.

## 2) How can multiple peripheral devices use the same I2C bus? How does the main I2C controller know when to transmit or receive data from the peripheral device?

Multiple peripheral devices can use the same I2C bus because each has an address. The controller starts a transaction by sending the address of the peripheral it wants to communicate with, followed by a bit indicating whether it wants to read or write. The addressed peripheral responds while the others ignore the transaction.

## 3)What are some advantages and disadvantages of using I2C? List at least three reasons for each.

Advantages:

It uses only two signal wires even when several devices share the bus.

Each device has an address so the controller can select a peripheral.

It supports acknowledgments which check whether a device responded.

Disadvantages:

It is generally slower than SPI.

The shared bus allows only one data transfer at a time.

The bus needs pull-up resistors, and its speed and reliable cable length are limited by the bus capacitance.

## 4)Based on your results from the Procedure section, what was your measured SCL clock frequency? Is this value higher or lower than the expected SCL frequency? If there is a discrepancy between the measured and expected clock frequency values, explain why.

The oscilloscope cursor reading showed at 26.00 us which corresponds to approximately 38.46 kHz. THis is lower than the expected SCL frequency of 400 kHz. What I think happened was that we may have placed the cursors across multiple clock periods instead of between adjacent falling edges.

# Pictures
![I2C Transaction](pics/ece528L_i2c_transaction.png)

![OPT3001 I2C Address](pics/ece528L_opt3001_i2c_address.png)

![I2C Clock Frequency](pics/ece528L_i2c_clk_freq.png)

# ECE 528/L Lab 5 — Light Detection

## Overview

This lab connects the OPT3001 ambient light sensor to the MSP432 using I²C. The program reads light intensity in lux, prints the readings to a serial terminal, and adjusts the TI-RSLK robot’s motor duty cycle based on the measured light level.

## Analysis and Results

- **Light readings.** Moving a flashlight closer to the sensor is expected to increase the lux reading in the serial terminal. The highest reading from the flashlight test serves as an upper reference for mapping light intensity to motor duty cycle.
- **Motor response.** Below the selected low-light threshold, the motors are expected to stop. As the measured light level rises above the threshold, the duty cycle should increase gradually and remain at or below 70%.
- **I²C timing.** The expected SCL clock frequency is 400 kHz, which corresponds to a period of approximately 2.5 µs on the oscilloscope.

## Known Issues or Limitations

- The lux reading includes light from the flashlight and the surroundings. Changes in room lighting, shadows, or sensor angle can affect when the robot starts moving and how quickly the duty cycle increases.
- At low duty cycles, the motors may receive a PWM signal before producing enough torque to move the robot. The point at which the robot starts moving can vary with battery charge and floor surface.

## Author Contributions

Jose Flores and Erendira Miranda worked together on this lab.
