#include "WS2812B.h"

#define LED_PIN 18
#define LED_COUNT 64      // Number of LEDs

WS2812B strip(LED_PIN, LED_COUNT);

void basicColors() {
    Serial.println("Basic colors test...");
    
    // Red
    strip.fill(15, 0, 0);
    strip.show();
    delay(1000);
    
    // Green
    strip.fill(0, 15, 0);
    strip.show();
    delay(1000);
    
    // Blue
    strip.fill(0, 0, 15);
    strip.show();
    delay(1000);
    
    // White
    strip.fill(15, 15, 15);
    strip.show();
    delay(1000);
    
    // Turn off
    strip.clear();
    strip.show();
}

void colorWipeTest() {
    Serial.println("Color wipe test...");
    
    // Red wipe
    strip.colorWipe(strip.Color(15, 0, 0), 100);
    delay(500);
    
    // Green wipe
    strip.colorWipe(strip.Color(0, 15, 0), 100);
    delay(500);
    
    // Blue wipe
    strip.colorWipe(strip.Color(0, 0, 15), 100);
    delay(500);
    
    // Clear
    strip.colorWipe(strip.Color(0, 0, 0), 50);
}

void hsvColorTest() {
    Serial.println("HSV color test...");
    
    for(uint16_t hue = 0; hue < 65536; hue += 1000) {
        uint32_t color = strip.ColorHSV(hue);
        strip.fill(color);
        strip.show();
        delay(50);
    }
    
    strip.clear();
    strip.show();
}

void brightnessTest() {
    Serial.println("Brightness test...");
    
    // Brightness test with white color
    strip.fill(15, 15, 15);
    
    // Increase brightness
    for(int brightness = 0; brightness <= 15; brightness += 5) {
        strip.fill(15, 15, 15);
        strip.setBrightness(brightness);
        strip.show();
        delay(50);
    }
    
    // Decrease brightness
    for(int brightness = 15; brightness >= 0; brightness -= 5) {
        strip.fill(15, 15, 15);
        strip.setBrightness(brightness);
        strip.show();
        delay(50);
    }
    
    strip.clear();
    strip.show();
}

// Example of receiving commands from the serial monitor
void serialCommands() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        
        if (command == "red") {
            strip.fill(15, 0, 0);
            strip.show();
            Serial.println("Set to red");
        }
        else if (command == "green") {
            strip.fill(0, 15, 0);
            strip.show();
            Serial.println("Set to green");
        }
        else if (command == "blue") {
            strip.fill(0, 0, 15);
            strip.show();
            Serial.println("Set to blue");
        }
        else if (command == "off") {
            strip.clear();
            strip.show();
            Serial.println("LEDs turned off");
        }
        else if (command == "rainbow") {
            Serial.println("Rainbow mode");
            for(int i = 0; i < 100; i++) {
                strip.rainbow(20);
            }
        }
        else {
            Serial.println("Invalid command. Usage: red, green, blue, off, rainbow");
        }
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("WS2812B LED Test Starting...");
    
    // Initialize the LED strip
    if (!strip.begin()) {
        Serial.println("LED strip could not be initialized!");
        while(1) delay(1000);
    }
    
    // Clear all LEDs
    strip.clear();
    strip.show();
    
    Serial.println("WS2812B ready!");
}

void loop() {
    // Test 1: Basic colors
    basicColors();
    delay(1000);
    
    // Test 2: Rainbow effect
    for(int i = 0; i < 50; i++) {
        strip.rainbow(50);
    }
    
    // Test 3: Color wipe
    colorWipeTest();
    delay(1000);
    
    // Test 4: Theater chase effect
    for(int i = 0; i < 30; i++) {
        strip.theaterChase(strip.Color(15, 0, 0), 100); // Red
    }
    
    // Test 5: HSV color transition
    hsvColorTest();
    delay(1000);
    
    // Test 6: Brightness test
    brightnessTest();
    delay(1000);
}

