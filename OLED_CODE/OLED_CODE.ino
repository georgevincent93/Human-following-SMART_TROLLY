#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Create two display objects for two OLEDs
Adafruit_SSD1306 display1(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Eye variables for both displays
float pupilX1 = 64, pupilY1 = 32;   // OLED1 pupil
float pupilX2 = 64, pupilY2 = 32;   // OLED2 pupil
float targetX1 = 64, targetY1 = 32;
float targetX2 = 64, targetY2 = 32;

// Bigger square eye boundaries
int eyeLeft = 34, eyeRight = 94;
int eyeTop = 12, eyeBottom = 52;

void setup() {
  Serial.begin(115200);

  // Initialize both OLEDs
  if (!display1.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED1 allocation failed"));
    for (;;);
  }
  if (!display2.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
    Serial.println(F("OLED2 allocation failed"));
    for (;;);
  }

  display1.clearDisplay(); display1.display();
  display2.clearDisplay(); display2.display();
}

// Draw square eye on a given display
void drawSquareEye(Adafruit_SSD1306 &disp, float px, float py, bool blink = false) {
  disp.clearDisplay();
  disp.drawRect(eyeLeft, eyeTop, eyeRight - eyeLeft, eyeBottom - eyeTop, WHITE);

  if (blink) {
    disp.fillRect(eyeLeft, (eyeTop + eyeBottom)/2 - 3, eyeRight - eyeLeft, 6, WHITE);
  } else {
    int pupilSize = 10;
    int pxClamped = constrain(px, eyeLeft + pupilSize/2, eyeRight - pupilSize/2);
    int pyClamped = constrain(py, eyeTop + pupilSize/2, eyeBottom - pupilSize/2);
    disp.fillRect(pxClamped - pupilSize/2, pyClamped - pupilSize/2, pupilSize, pupilSize, WHITE);
  }
  disp.display();
}

void loop() {
  // Move pupils to random positions inside square
  targetX1 = random(eyeLeft + 5, eyeRight - 5);
  targetY1 = random(eyeTop + 5, eyeBottom - 5);
  targetX2 = random(eyeLeft + 5, eyeRight - 5);
  targetY2 = random(eyeTop + 5, eyeBottom - 5);

  for (int i = 0; i < 10; i++) {
    pupilX1 += (targetX1 - pupilX1) / 10;
    pupilY1 += (targetY1 - pupilY1) / 10;
    pupilX2 += (targetX2 - pupilX2) / 10;
    pupilY2 += (targetY2 - pupilY2) / 10;

    drawSquareEye(display1, pupilX1, pupilY1, false);
    drawSquareEye(display2, pupilX2, pupilY2, false);

    delay(100);
  }

  // Blink both eyes
  drawSquareEye(display1, pupilX1, pupilY1, true);
  drawSquareEye(display2, pupilX2, pupilY2, true);
  delay(200); // blink duration
  drawSquareEye(display1, pupilX1, pupilY1, false);
  drawSquareEye(display2, pupilX2, pupilY2, false);

  delay(random(2000, 5000)); // wait before next blink
}
