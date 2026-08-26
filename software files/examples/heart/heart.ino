#include "WS2812B.h"

#define LED_PIN 18
#define LED_COUNT 64  
#define MATRIX_WIDTH 8
#define MATRIX_HEIGHT 8

WS2812B strip(LED_PIN, LED_COUNT);

// 8x8 heart pattern (1 = LED on, 0 = LED off)
const uint8_t heartPattern[8][8] = {
  {0, 1, 1, 0, 0, 1, 1, 0},
  {1, 1, 1, 1, 1, 1, 1, 1},
  {1, 1, 1, 1, 1, 1, 1, 1},
  {1, 1, 1, 1, 1, 1, 1, 1},
  {0, 1, 1, 1, 1, 1, 1, 0},
  {0, 0, 1, 1, 1, 1, 0, 0},
  {0, 0, 0, 1, 1, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};

// Different heart sizes for heart animation
const uint8_t heartSmall[8][8] = {
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 0, 0, 1, 0, 0},
  {0, 1, 1, 1, 1, 1, 1, 0},
  {0, 1, 1, 1, 1, 1, 1, 0},
  {0, 0, 1, 1, 1, 1, 0, 0},
  {0, 0, 0, 1, 1, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};

// Convert matrix coordinate to LED index
// Zig-zag wiring assumption (common)
uint16_t getPixelIndex(uint8_t x, uint8_t y) {
  if (x >= MATRIX_WIDTH || y >= MATRIX_HEIGHT) {
    return LED_COUNT; // Invalid index
  }
  
  // Even rows left to right, odd rows right to left
  if (y % 2 == 0) {
    return y * MATRIX_WIDTH + x;
  } else {
    return y * MATRIX_WIDTH + (x);
  }
}

// Draw heart pattern
void drawHeart(const uint8_t pattern[8][8], uint32_t color) {
  strip.clear();
  
  for (uint8_t y = 0; y < MATRIX_HEIGHT; y++) {
    for (uint8_t x = 0; x < MATRIX_WIDTH; x++) {
      if (pattern[y][x] == 1) {
        uint16_t pixelIndex = getPixelIndex(x, y);
        if (pixelIndex < LED_COUNT) {
          strip.setPixelColor(pixelIndex, color);
        }
      }
    }
  }
  
  strip.show();
}

// Color changing heart
void colorChangingHeart() {
  Serial.println("Color changing heart...");
  
  uint32_t colors[] = {
    strip.Color(50, 0, 0),   // Red
    strip.Color(50, 20, 75), // Pink
    strip.Color(50, 0, 50),  // Magenta
    strip.Color(138, 43, 62), // Purple
    strip.Color(50, 50, 50) // White
  };
  
  for (int cycle = 0; cycle < 3; cycle++) {
    for (int c = 0; c < 5; c++) {
      drawHeart(heartPattern, colors[c]);
      delay(800);
    }
  }
}

// Heartbeat animation
void heartBeat() {
  Serial.println("Heartbeat animation...");
  
  for (int beat = 0; beat < 5; beat++) {
    // Small heart
    drawHeart(heartSmall, strip.Color(50, 0, 0));
    delay(200);
    
    // Big heart
    drawHeart(heartPattern, strip.Color(50, 50, 50));
    delay(300);
    
    // Very big heart (brighter)
    drawHeart(heartPattern, strip.Color(50, 0, 0));
    delay(200);
    
    // Shrink back
    drawHeart(heartSmall, strip.Color(200, 0, 0));
    delay(200);
    
    // Short pause
    strip.clear();
    strip.show();
    delay(400);
  }
}

// Rainbow colored heart
void rainbowHeart() {
  Serial.println("Rainbow heart...");
  
  for (uint16_t hue = 0; hue < 65536; hue += 2000) {
    uint32_t color = strip.ColorHSV(hue, 50, 200);
    drawHeart(heartPattern, color);
    delay(100);
  }
}

// Sparkling heart effect
void sparklingHeart() {
  Serial.println("Sparkling heart...");
  
  for (int sparkle = 0; sparkle < 50; sparkle++) {
    drawHeart(heartPattern, strip.Color(50, 0, 0));
    
    // Sparkle random points
    for (int i = 0; i < 5; i++) {
      uint8_t x = random(8);
      uint8_t y = random(8);
      
      if (heartPattern[y][x] == 1) {
        uint16_t pixelIndex = getPixelIndex(x, y);
        if (pixelIndex < LED_COUNT) {
          strip.setPixelColor(pixelIndex, strip.Color(50, 50, 50));
        }
      }
    }
    
    strip.show();
    delay(200);
  }
}

// Draw the heart line by line
void drawHeartProgressive() {
  Serial.println("Draw the heart line by line...");
  
  strip.clear();
  strip.show();
  delay(500);
  
  for (uint8_t y = 0; y < MATRIX_HEIGHT; y++) {
    for (uint8_t x = 0; x < MATRIX_WIDTH; x++) {
      if (heartPattern[y][x] == 1) {
        uint16_t pixelIndex = getPixelIndex(x, y);
        if (pixelIndex < LED_COUNT) {
          strip.setPixelColor(pixelIndex, strip.Color(50, 0, 0));
          strip.show();
          delay(150);
        }
      }
    }
  }
  
  delay(1000);
}

// Serial monitor commands
void checkSerialCommands() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();
    
    if (command == "heart") {
      drawHeart(heartPattern, strip.Color(50, 0, 0));
    }
    else if (command == "pink") {
      drawHeart(heartPattern, strip.Color(50, 20, 147));
    }
    else if (command == "beat") {
      heartBeat();
    }
    else if (command == "rainbow") {
      rainbowHeart();
    }
    else if (command == "sparkle") {
      sparklingHeart();
    }
    else if (command == "draw") {
      drawHeartProgressive();
    }
    else if (command == "off") {
      strip.clear();
      strip.show();
    }
    else {
      Serial.println("Commands: heart, pink, beat, rainbow, sparkle, draw, off");
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("8x8 LED Matrix Heart Pattern");
  
  if (!strip.begin()) {
    Serial.println("LED strip could not be initialized!");
    while(1) delay(1000);
  }
  
  strip.clear();
  strip.show();
  
  Serial.println("Matrix ready!");
}

void loop() {
  // Test 1: Static red heart
  drawHeart(heartPattern, strip.Color(50, 0, 0));
  delay(2000);
  
  // Test 2: Color changing heart
  colorChangingHeart();
  
  // Test 3: Heartbeat animation
  heartBeat();
  
  // Test 4: Rainbow heart
  rainbowHeart();
  
  delay(1000);
}