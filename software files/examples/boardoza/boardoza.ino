#include "WS2812B.h"

#define LED_PIN 18
#define LED_COUNT 64  
#define MATRIX_WIDTH 8
#define MATRIX_HEIGHT 8

WS2812B strip(LED_PIN, LED_COUNT);

// Letter B
const uint8_t letterB[8][8] = {
  {0, 1, 1, 1, 1, 0, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 1, 1, 1, 0, 0, 0},
  {0, 1, 1, 1, 1, 0, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 1, 1, 1, 0, 0, 0}
};

// Letter O
const uint8_t letterO[8][8] = {
  {0, 0, 1, 1, 1, 1, 0, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 0, 1, 1, 1, 1, 0, 0}
};

// Letter A
const uint8_t letterA[8][8] = {
  {0, 0, 1, 1, 1, 0, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 1, 1, 1, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};

// Letter R
const uint8_t letterR[8][8] = {
  {0, 1, 1, 1, 1, 0, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 1, 1, 1, 0, 0, 0},
  {0, 1, 0, 1, 0, 0, 0, 0},
  {0, 1, 0, 0, 1, 0, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};

// Letter D
const uint8_t letterD[8][8] = {
  {0, 1, 1, 1, 1, 0, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 1, 0, 0},
  {0, 1, 1, 1, 1, 0, 0, 0}
};

// Letter Z
const uint8_t letterZ[8][8] = {
  {0, 1, 1, 1, 1, 1, 1, 0},
  {0, 0, 0, 0, 0, 1, 0, 0},
  {0, 0, 0, 0, 1, 0, 0, 0},
  {0, 0, 0, 1, 0, 0, 0, 0},
  {0, 0, 1, 0, 0, 0, 0, 0},
  {0, 1, 0, 0, 0, 0, 0, 0},
  {0, 1, 0, 0, 0, 0, 0, 0},
  {0, 1, 1, 1, 1, 1, 1, 0}
};

// Array holding BOARDOZA letters in order
const uint8_t (*boardozaLetters[])[8][8] = {&letterB, &letterO, &letterA, &letterR, &letterD, &letterO, &letterZ, &letterA};
const int wordLength = 8;

// Convert matrix coordinate to LED index
uint16_t getPixelIndex(uint8_t x, uint8_t y) {
  if (x >= MATRIX_WIDTH || y >= MATRIX_HEIGHT) {
    return LED_COUNT; // Invalid index
  }
  
  // Even rows left to right, odd rows right to left (as in your code)
  if (y % 2 == 0) {
    return y * MATRIX_WIDTH + x;
  } else {
    return y * MATRIX_WIDTH + (x); // Your code's arrangement
  }
}

// Display a single letter
void displayLetter(const uint8_t pattern[8][8], uint32_t color) {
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

// Display BOARDOZA letter by letter
void displayBoardoza(uint32_t color, uint16_t delayTime = 1000) {
  Serial.println("Displaying: BOARDOZA");
  
  for (int i = 0; i < wordLength; i++) {
    displayLetter(*boardozaLetters[i], color);
    delay(delayTime);
  }
}

// Colorful BOARDOZA display
void displayBoardozaColorful(uint16_t delayTime = 800) {
  Serial.println("Colorful BOARDOZA display...");
  
  uint32_t colors[] = {
    strip.Color(50, 0, 0),    // B - Red
    strip.Color(0, 50, 0),    // O - Green  
    strip.Color(0, 0, 50),    // A - Blue
    strip.Color(50, 50, 0),   // R - Yellow
    strip.Color(50, 0, 50),   // D - Magenta
    strip.Color(0, 50, 50),   // O - Cyan
    strip.Color(50, 25, 0),   // Z - Orange
    strip.Color(25, 0, 50)    // A - Purple
  };
  
  for (int i = 0; i < wordLength; i++) {
    displayLetter(*boardozaLetters[i], colors[i]);
    delay(delayTime);
  }
}

// Build BOARDOZA pixel by pixel
void buildBoardoza(uint32_t color, uint16_t pixelDelay = 100) {
  Serial.println("Building BOARDOZA...");
  
  for (int letterIndex = 0; letterIndex < wordLength; letterIndex++) {
    strip.clear();
    strip.show();
    delay(300);
    if (letterIndex%2==0)
        color=15<<16;
    else  
        color=0x0F0F0F;  
    const uint8_t (*currentLetter)[8] = *boardozaLetters[letterIndex];
    
    for (uint8_t y = 0; y < MATRIX_HEIGHT; y++) {
        
      for (uint8_t x = 0; x < MATRIX_WIDTH; x++) {
        if (currentLetter[y][x] == 1) {
          uint16_t pixelIndex = getPixelIndex(x, y);
          if (pixelIndex < LED_COUNT) {
            
            strip.setPixelColor(pixelIndex, color);
            strip.show();
            delay(pixelDelay);
          }
        }
      }
    }
    
    delay(200);
  }
}

// Blink BOARDOZA
void blinkBoardoza(uint32_t color, int blinkCount = 3) {
  Serial.println("BOARDOZA blinking...");
  
  for (int blink = 0; blink < blinkCount; blink++) {
    for (int i = 0; i < wordLength; i++) {
      displayLetter(*boardozaLetters[i], color);
      delay(200);
      strip.clear();
      strip.show();
      delay(200);
    }
  }
}

// Rainbow BOARDOZA
void rainbowBoardoza() {
  Serial.println("Rainbow BOARDOZA...");
  
  for (int i = 0; i < wordLength; i++) {
    uint16_t hue = (i * 65536) / wordLength;
    uint32_t color = strip.ColorHSV(hue, 255, 100);
    displayLetter(*boardozaLetters[i], color);
    delay(800);
  }
}

// Serial monitor commands
void checkSerialCommands() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();
    
    if (command == "boardoza") {
      displayBoardoza(strip.Color(50, 0, 0), 1000);
    }
    else if (command == "colorful") {
      displayBoardozaColorful(800);
    }
    else if (command == "build") {
      buildBoardoza(strip.Color(0, 50, 0), 80);
    }
    else if (command == "blink") {
      blinkBoardoza(strip.Color(50, 50, 0), 3);
    }
    else if (command == "rainbow") {
      rainbowBoardoza();
    }
    else if (command == "b") {
      displayLetter(letterB, strip.Color(50, 0, 0));
    }
    else if (command == "o") {
      displayLetter(letterO, strip.Color(0, 50, 0));
    }
    else if (command == "a") {
      displayLetter(letterA, strip.Color(0, 0, 50));
    }
    else if (command == "r") {
      displayLetter(letterR, strip.Color(50, 50, 0));
    }
    else if (command == "d") {
      displayLetter(letterD, strip.Color(50, 0, 50));
    }
    else if (command == "z") {
      displayLetter(letterZ, strip.Color(0, 50, 50));
    }
    else if (command == "off") {
      strip.clear();
      strip.show();
      Serial.println("LEDs turned off");
    }
    else {
      Serial.println("Commands: boardoza, colorful, build, blink, rainbow, b, o, a, r, d, z, off");
    }
  }
}

void continuousScrollingBoardoza(uint32_t color, uint16_t scrollDelay = 100) {
  static int globalOffset = 8;
  static int currentLetter = 0;
  
  strip.clear();
  
  // Draw current letter
  const uint8_t (*letter)[8] = *boardozaLetters[currentLetter];
  
  for (uint8_t y = 0; y < MATRIX_HEIGHT; y++) {
    for (uint8_t x = 0; x < MATRIX_WIDTH; x++) {
      int sourceX = x - globalOffset;
      
      if (sourceX >= 0 && sourceX < MATRIX_WIDTH && letter[y][sourceX] == 1) {
        uint16_t pixelIndex = getPixelIndex(x, y);
        if (pixelIndex < LED_COUNT) {
          strip.setPixelColor(pixelIndex, color);
        }
      }
    }
  }
  
  strip.show();
  
  // Decrease offset (move right to left)
  globalOffset--;
  
  // Move to next letter if current one is done
  if (globalOffset < -8) {
    globalOffset = 8;
    currentLetter = (currentLetter + 1) % wordLength;
  }
  
  delay(scrollDelay);
}

void setup() {
  Serial.begin(115200);
  Serial.println("8x8 LED Matrix BOARDOZA Display");
  
  if (!strip.begin()) {
    Serial.println("LED strip could not be initialized!");
    while(1) delay(1000);
  }
  
  strip.clear();
  strip.show();
  
  Serial.println("Matrix ready!");
  Serial.println("Serial commands:");
  Serial.println("boardoza - Normal BOARDOZA");
  Serial.println("colorful - Colorful BOARDOZA");
  Serial.println("build - Build");
  Serial.println("blink - Blink");
  Serial.println("rainbow - Rainbow");
  Serial.println("b, o, a, r, d, z - Single letter");
  Serial.println("off - Turn off");
}

void loop() {
  // Test 1: Normal BOARDOZA
  displayBoardoza(strip.Color(50, 0, 0), 350);
  delay(2000);
  
  // Test 2: Colorful BOARDOZA
  displayBoardozaColorful(250);
  delay(1000);
 
  // Test 3: Build
  buildBoardoza(strip.Color(50, 0, 0), 40);
  delay(1000);

  continuousScrollingBoardoza(strip.Color(50, 0, 0), 100);
  delay(1000);
  // Test 4: Rainbow
  rainbowBoardoza();
  delay(1000);
  
  // Check serial commands
  checkSerialCommands();
}