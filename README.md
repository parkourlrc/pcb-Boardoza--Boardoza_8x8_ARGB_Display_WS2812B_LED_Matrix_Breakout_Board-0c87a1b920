# Boardoza 8x8 ARGB Display Breakout Board

The **Boardoza 8x8 ARGB Display** is a high-performance **24-bit color LED matrix breakout board** featuring 64 individually addressable **XINGLIGHT XL-5050RGBC-WS2812B-S** LEDs. Each LED integrates its own control circuitry, allowing precise independent control of color and brightness through a single-wire digital communication interface. Designed for smooth animations and vibrant lighting effects, this board offers reliable performance with high refresh rates and stable signal transmission.

This breakout board is ideal for applications such as **robotics, IoT projects, smart lighting systems, wearable electronics, interactive displays, gaming projects, and custom visual effects**. Thanks to its **cascading capability** and compact square layout, multiple boards can easily be combined to create larger LED matrices and advanced lighting installations.


|Front Side|Back Side|
|:---:|:---:|
| ![8x8 ARGB Display Front](./assets/8x8ARGBDISPLAY%20Front.png)| ![8x8 ARGB Display Back](./assets/8x8ARGBDISPLAY%20Back.png)|

---

## Key Features

- **64 Individually Addressable LEDs:** Control each LED independently for animations, effects, and colorful patterns.
- **Integrated WS2812B-S Driver:** Built-in LED driver simplifies hardware design and reduces external component requirements.
- **High-Speed Data Transfer:** Supports communication speeds up to **800Kbps** for smooth visual performance.
- **Cascadable Design:** Data Input (DI) and Data Output (DO) pins allow seamless chaining of multiple boards.
- **High Color Consistency:** Provides stable and vivid RGB color output across the entire display.
- **Signal Reshaping Circuit:** Maintains reliable signal quality across long LED chains.
- **Wide Compatibility:** Works with popular development platforms such as Arduino, ESP32, Raspberry Pi, STM32, and more.

---

## Technical Specifications

**Model:** 8x8 ARGB Display  
**Manufacturer:** Boardoza  
**Manufacturer IC:** XINGLIGHT   
**Input Voltage:** 3.3 VDC - 5 VDC    
**Functions:** ARGB LED Matrix Display  
**LED Count:** 64 LEDs (8x8 Matrix)   
**LED Type:** XL-5050RGBC-WS2812B-S with Integrated Driver IC   
**Communication Protocol:** Single-Wire Digital Interface  
**Data Transfer Rate:** Up to 800Kbps  
**Refresh Rate:** Up to 480Hz (Calculated for 64 LEDs)  
**Color Depth:** 24-Bit RGB  
**Light Intensity:**  
- Red: 400 - 600mcd  
- Green: 1000 - 1400mcd  
- Blue: 200 - 400mcd  

**Operating Temperature:** -30°C to +70°C  
**Board Dimensions:** 68.8mm x 68.8mm   

---

## Board Pinout

### ( J1 ) Data Input Connector

| Pin Number | Pin Name | Description |
| :---: | :---: | --- |
| 1 | VDD | Power Supply (3.3 VDC - 5 VDC) |
| 2 | DI | Data Input from MCU or Previous Matrix |
| 3 | GND | Ground |

### ( J2 ) Data Output Connector

| Pin Number | Pin Name | Description |
| :---: | :---: | --- |
| 1 | VDD | Power Supply (3.3 VDC - 5 VDC) |
| 2 | DO | Data Output to Next Matrix |
| 3 | GND | Ground |

### ( J3 ) Alternative Data Input Connector

| Pin Number | Pin Name | Description |
| :---: | :---: | --- |
| 1 | VDD | Power Supply (3.3 VDC - 5 VDC) |
| 2 | DI | Data Input from MCU or Previous Matrix |
| 3 | GND | Ground |

### ( J4 ) Alternative Data Output Connector

| Pin Number | Pin Name | Description |
| :---: | :---: | --- |
| 1 | VDD | Power Supply (3.3 VDC - 5 VDC) |
| 2 | DO | Data Output to Next Matrix |
| 3 | GND | Ground |

---

## Board Dimensions

<img src="./assets/8x8ARGBDISPLAY Dimensions.png" alt="8x8 ARGB Display Dimension" width="450"/>

---

## Step Files

[Boardoza 8x8 ARGB Display.step](./assets/8x8ARGBDISPLAY%20Step.step)

---

## Datasheet

[XL-5050RGBC-WS2812B-S Datasheet.pdf](./assets/8x8ARGBDISPLAY%20Datasheet.pdf)

---

## Version History

- V1.0.0 - Initial Release

---

## Support

- If you have any questions or need support, please contact support@boardoza.com

---

## **License**

This repository contains both hardware and software components:

### **Hardware Design**

[![CC BY-SA 4.0][cc-by-sa-shield]][cc-by-sa]

All hardware design files are licensed under [Creative Commons Attribution-ShareAlike 4.0 International License][cc-by-sa].

[cc-by-sa]: http://creativecommons.org/licenses/by-sa/4.0/
[cc-by-sa-shield]: https://img.shields.io/badge/License-CC%20BY--SA%204.0-lightgrey.svg

### **Software/Firmware**

[![BSD-3-Clause][bsd-shield]][bsd]

All software and firmware are licensed under [BSD 3-Clause License][bsd].

[bsd]: https://opensource.org/licenses/BSD-3-Clause
[bsd-shield]: https://img.shields.io/badge/License-BSD%203--Clause-blue.svg
