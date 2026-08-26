#include "WS2812B.h"
#include <esp32-hal.h>

/**
 * @brief Construct a new WS2812B object.
 * @param pin GPIO pin connected to the LED strip.
 * @param numLeds Number of LEDs in the strip.
 */
WS2812B::WS2812B(uint8_t pin, uint16_t numLeds) : pin(pin), numLeds(numLeds) {
    ledData = nullptr;
}

/**
 * @brief Destroy the WS2812B object and free allocated memory.
 */
WS2812B::~WS2812B() {
    if (ledData) {
        free(ledData);
    }
}

/**
 * @brief Initialize the LED strip and allocate memory.
 * @return true if initialization is successful, false otherwise.
 */
bool WS2812B::begin() {
    // 3 bytes (GRB) required for each LED
    ledData = (uint8_t*)malloc(numLeds * 3);
    if (!ledData) {
        return false;
    }
    
    // Turn off all LEDs
    memset(ledData, 0, numLeds * 3);
    
    // Set pin as output
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    
    return true;
}

/**
 * @brief Delay for a specified number of nanoseconds (optimized for ESP32).
 * @param ns Number of nanoseconds to delay.
 */
void WS2812B::delayNanoseconds(uint32_t ns) {
    // Optimized delay for ESP32
    uint32_t cycles = (ns * 240) / 1000; // Assuming 240MHz clock frequency
    
    if (cycles > 0) {
        __asm__ __volatile__ (
            "1: addi %0, %0, -1 \n"
            "   bnez %0, 1b     \n"
            : "=r" (cycles)
            : "0" (cycles)
        );
    }
}

/**
 * @brief Send a single bit to the LED strip.
 * @param bit Bit value to send (true for 1, false for 0).
 */
void WS2812B::sendBit(bool bit) {
    noInterrupts(); // Disable interrupts
    
    if (bit) {
        // Send 1 bit: 800ns HIGH, 450ns LOW
        digitalWrite(pin, HIGH);
        delayNanoseconds(T1H);
        digitalWrite(pin, LOW);
        delayNanoseconds(T1L);
    } else {
        // Send 0 bit: 400ns HIGH, 850ns LOW
        digitalWrite(pin, HIGH);
        delayNanoseconds(T0H);
        digitalWrite(pin, LOW);
        delayNanoseconds(T0L);
    }
    
    interrupts(); // Enable interrupts
}

/**
 * @brief Send a byte to the LED strip (MSB first).
 * @param byte Byte value to send.
 */
void WS2812B::sendByte(uint8_t byte) {
    // Send MSB first
    for (int i = 7; i >= 0; i--) {
        sendBit((byte >> i) & 1);
    }
}

/**
 * @brief Update the LED strip with the current color data.
 */
void WS2812B::show() {
    if (!ledData) return;
    
    // Send all LED data
    for (uint16_t i = 0; i < numLeds; i++) {

        // WS2812B uses GRB format (Green, Red, Blue)
        sendByte(ledData[i * 3 + 1]); // Green
        sendByte(ledData[i * 3]);     // Red
        sendByte(ledData[i * 3 + 2]); // Blue
    }
    
    // Send reset signal (minimum 50µs LOW)
    digitalWrite(pin, LOW);
    delayMicroseconds(50);
    
    // Reset the entire buffer for extra security
    digitalWrite(pin, LOW);
    delayMicroseconds(10);
}

/**
 * @brief Set the color of a specific pixel using RGB values.
 * @param index Index of the LED (0-based).
 * @param red Red component (0-255).
 * @param green Green component (0-255).
 * @param blue Blue component (0-255).
 */
void WS2812B::setPixelColor(uint16_t index, uint8_t red, uint8_t green, uint8_t blue) {
    if (index >= numLeds || !ledData) return;
    
    uint16_t offset = index * 3;
    ledData[offset] = red;
    ledData[offset + 1] = green;
    ledData[offset + 2] = blue;
}

/**
 * @brief Set the color of a specific pixel using a 32-bit color value.
 * @param index Index of the LED (0-based).
 * @param color 32-bit color value (0xRRGGBB).
 */
void WS2812B::setPixelColor(uint16_t index, uint32_t color) {
    uint8_t red = (color >> 16) & 0xFF;
    uint8_t green = (color >> 8) & 0xFF;
    uint8_t blue = color & 0xFF;
    setPixelColor(index, red, green, blue);
}

/**
 * @brief Fill all LEDs with the specified RGB color.
 * @param red Red component (0-255).
 * @param green Green component (0-255).
 * @param blue Blue component (0-255).
 */
void WS2812B::fill(uint8_t red, uint8_t green, uint8_t blue) {
    for (uint16_t i = 0; i < numLeds; i++) {
        setPixelColor(i, red, green, blue);
    }
}

/**
 * @brief Fill all LEDs with the specified 32-bit color value.
 * @param color 32-bit color value (0xRRGGBB).
 */
void WS2812B::fill(uint32_t color) {
    for (uint16_t i = 0; i < numLeds; i++) {
        setPixelColor(i, color);
    }
}

/**
 * @brief Clear all LEDs (set to black/off).
 */
void WS2812B::clear() {
    fill(0, 0, 0);
}

/**
 * @brief Set the brightness of all LEDs.
 * @param brightness Brightness value (0-255).
 */
void WS2812B::setBrightness(uint8_t brightness) {
    if (!ledData) return;
    
    for (uint16_t i = 0; i < numLeds * 3; i++) {
        ledData[i] = (ledData[i] * brightness) / 255;
    }
}

/**
 * @brief Create a 32-bit color value from RGB components.
 * @param red Red component (0-255).
 * @param green Green component (0-255).
 * @param blue Blue component (0-255).
 * @return 32-bit color value (0xRRGGBB).
 */
uint32_t WS2812B::Color(uint8_t red, uint8_t green, uint8_t blue) {
    return ((uint32_t)red << 16) | ((uint32_t)green << 8) | blue;
}

/**
 * @brief Create a 32-bit color value from HSV components.
 * @param hue Hue value (0-65535).
 * @param sat Saturation (0-255).
 * @param val Value/Brightness (0-255).
 * @return 32-bit color value (0xRRGGBB).
 */
uint32_t WS2812B::ColorHSV(uint16_t hue, uint8_t sat, uint8_t val) {
    uint8_t r, g, b;
    
    // Convert HSV to RGB
    uint8_t region = hue / 43;
    uint8_t remainder = (hue - (region * 43)) * 6;
    
    uint8_t p = (val * (255 - sat)) >> 8;
    uint8_t q = (val * (255 - ((sat * remainder) >> 8))) >> 8;
    uint8_t t = (val * (255 - ((sat * (255 - remainder)) >> 8))) >> 8;
    
    switch (region) {
        case 0: r = val; g = t; b = p; break;
        case 1: r = q; g = val; b = p; break;
        case 2: r = p; g = val; b = t; break;
        case 3: r = p; g = q; b = val; break;
        case 4: r = t; g = p; b = val; break;
        default: r = val; g = p; b = q; break;
    }
    
    return Color(r, g, b);
}

/**
 * @brief Get the color of a specific pixel.
 * @param index Index of the LED (0-based).
 * @return 32-bit color value (0xRRGGBB).
 */
uint32_t WS2812B::getPixelColor(uint16_t index) const {
    if (index >= numLeds || !ledData) return 0;
    
    uint16_t offset = index * 3;
    return Color(ledData[offset], ledData[offset + 1], ledData[offset + 2]);
}

/**
 * @brief Display a rainbow animation across the LED strip.
 * @param wait Delay time between updates (milliseconds).
 */
void WS2812B::rainbow(uint8_t wait) {
    static uint16_t hue = 0;
    
    for (uint16_t i = 0; i < numLeds; i++) {
        uint16_t pixelHue = hue + (i * 65536L / numLeds);
        setPixelColor(i, ColorHSV(pixelHue));
    }
    
    show();
    hue += 256;
    if (hue >= 65536) hue = 0;
    
    delay(wait);
}

/**
 * @brief Fill the strip with a color one by one, with a delay between each.
 * @param color 32-bit color value (0xRRGGBB).
 * @param wait Delay time between updates (milliseconds).
 */
void WS2812B::colorWipe(uint32_t color, uint8_t wait) {
    for (uint16_t i = 0; i < numLeds; i++) {
        setPixelColor(i, color);
        show();
        delay(wait);
    }
}

/**
 * @brief Theater chase animation with a given color.
 * @param color 32-bit color value (0xRRGGBB).
 * @param wait Delay time between updates (milliseconds).
 */
void WS2812B::theaterChase(uint32_t color, uint8_t wait) {
    static uint8_t step = 0;
    
    clear();
    for (uint16_t i = step; i < numLeds; i += 3) {
        setPixelColor(i, color);
    }
    show();
    
    step = (step + 1) % 3;
    delay(wait);
}