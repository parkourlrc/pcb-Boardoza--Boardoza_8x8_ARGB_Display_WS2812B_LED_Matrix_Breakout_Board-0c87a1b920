#ifndef WS2812B_H
#define WS2812B_H

#include <Arduino.h>

class WS2812B {
private:
    uint8_t pin;
    uint16_t numLeds;
    uint8_t* ledData;
    
    // Timing constants (nanoseconds)
    static const uint32_t T0H = 10;   // 0 bit HIGH time (ns)
    static const uint32_t T0L = 85;   // 0 bit LOW time (ns)
    static const uint32_t T1H = 85;   // 1 bit HIGH time (ns)
    static const uint32_t T1L = 5;   // 1 bit LOW time (ns)
    static const uint32_t RESET_TIME = 5000; // Reset time (ns)
    
    void sendBit(bool bit);
    void sendByte(uint8_t byte);
    void delayNanoseconds(uint32_t ns);

public:
    WS2812B(uint8_t pin, uint16_t numLeds);
    ~WS2812B();
    
    bool begin();
    void setPixelColor(uint16_t index, uint8_t red, uint8_t green, uint8_t blue);
    void setPixelColor(uint16_t index, uint32_t color);
    void fill(uint8_t red, uint8_t green, uint8_t blue);
    void fill(uint32_t color);
    void clear();
    void show();
    void setBrightness(uint8_t brightness);
    
    // Color helper functions
    static uint32_t Color(uint8_t red, uint8_t green, uint8_t blue);
    static uint32_t ColorHSV(uint16_t hue, uint8_t sat = 255, uint8_t val = 255);
    
    // Effect functions
    void rainbow(uint8_t wait = 50);
    void colorWipe(uint32_t color, uint8_t wait = 50);
    void theaterChase(uint32_t color, uint8_t wait = 50);
    
    uint16_t numPixels() const { return numLeds; }
    uint32_t getPixelColor(uint16_t index) const;
};

#endif