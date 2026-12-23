// ESP32 OLED menu | Three-button interface demonstration
// See README.md for wiring, dependencies and navigation checks.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SSD1306_I2C_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
#define LED_PIN 27
#define UP_BUTTON_PIN 32
#define DOWN_BUTTON_PIN 22
#define SELECT_BUTTON_PIN 33

enum MenuItem { DISPLAY_INFO, BUTTON_INFO, ABOUT, NUM_MENU_ITEMS };
MenuItem selectedMenuItem = DISPLAY_INFO;
int firstVisibleMenuItem = 0;
bool showingInfo = false;

void drawBorder() {
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
}

void displayInfo(String title, String info1, String info2, String info3) {
  display.clearDisplay();
  drawBorder();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(4, 4);
  display.println(title);
  display.drawLine(0, 14, SCREEN_WIDTH - 1, 14, SSD1306_WHITE);

  display.setCursor(4, 18);
  display.println(info1);
  display.setCursor(4, 28);
  display.println(info2);
  display.setCursor(4, 38);
  display.println(info3);
  display.display();
}

void initDisplay() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, SSD1306_I2C_ADDRESS, true, false)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (true) {
      delay(1000);
    }
  }
  display.setTextWrap(false);
}

void drawMenu() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.fillRect(0, 0, SCREEN_WIDTH, 16, SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(5, 4);
  display.setTextSize(1);
  display.println("Home");

  const char *menuLabels[NUM_MENU_ITEMS] = {
    "OLED settings", "Button pins", "About"
  };

  display.setTextColor(SSD1306_WHITE);
  for (int i = 0; i < 2; i++) {
    int menuIndex = (firstVisibleMenuItem + i) % NUM_MENU_ITEMS;
    int16_t x = 5;
    int16_t y = 20 + (i * 20);

    if (selectedMenuItem == menuIndex) {
      display.fillRect(0, y - 2, SCREEN_WIDTH, 15, SSD1306_WHITE);
      display.setTextColor(SSD1306_BLACK);
    } else {
      display.setTextColor(SSD1306_WHITE);
    }
    display.setCursor(x, y);
    display.setTextSize(1);
    display.println(menuLabels[menuIndex]);
  }

  display.display();
}

void executeSelectedMenuItem() {
  showingInfo = !showingInfo;
  if (!showingInfo) {
    drawMenu();
    return;
  }
  switch (selectedMenuItem) {
    case DISPLAY_INFO:
      displayInfo("OLED settings", "SSD1306 128x64 0x3C", "SDA 5 / SCL 4", "SELECT to return");
      break;
    case BUTTON_INFO:
      displayInfo("Button pins", "UP 32 / DOWN 22", "SELECT 33", "SELECT to return");
      break;
    case ABOUT:
      displayInfo("About", "ESP32 OLED menu", "Three-button demo", "SELECT to return");
      break;
    default:
      break;
  }
}

// Accept one event per press, after the input has been stable for 100 ms.
constexpr uint32_t DEBOUNCE_MS = 100;
constexpr uint8_t NO_BUTTON = 255;

uint8_t readButton() {
  if (digitalRead(UP_BUTTON_PIN) == LOW) return UP_BUTTON_PIN;
  if (digitalRead(DOWN_BUTTON_PIN) == LOW) return DOWN_BUTTON_PIN;
  if (digitalRead(SELECT_BUTTON_PIN) == LOW) return SELECT_BUTTON_PIN;
  return NO_BUTTON;
}

void handleMenuSelection() {
  static uint8_t candidate = NO_BUTTON;
  static uint8_t stable = NO_BUTTON;
  static uint32_t changedAt = 0;
  const uint8_t button = readButton();
  const uint32_t now = millis();

  if (button != candidate) {
    candidate = button;
    changedAt = now;
  }
  if (candidate == stable || now - changedAt < DEBOUNCE_MS) return;
  stable = candidate;
  digitalWrite(LED_PIN, stable == NO_BUTTON ? LOW : HIGH);

  if (stable == NO_BUTTON) return;
  if (stable == SELECT_BUTTON_PIN) {
    executeSelectedMenuItem();
    return;
  }
  if (showingInfo) return;

  const int step = stable == UP_BUTTON_PIN ? -1 : 1;
  selectedMenuItem = static_cast<MenuItem>(
      (selectedMenuItem + step + NUM_MENU_ITEMS) % NUM_MENU_ITEMS);

  // Keep the highlighted row within the two visible entries.
  if (selectedMenuItem < firstVisibleMenuItem) {
    firstVisibleMenuItem = selectedMenuItem;
  } else if (selectedMenuItem >= firstVisibleMenuItem + 2) {
    firstVisibleMenuItem = selectedMenuItem - 1;
  }
  drawMenu();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(5, 4);
  Wire.setClock(100000);
  initDisplay();
  pinMode(UP_BUTTON_PIN, INPUT_PULLUP);
  pinMode(DOWN_BUTTON_PIN, INPUT_PULLUP);
  pinMode(SELECT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  drawMenu();
}

void loop() {
  handleMenuSelection();
  delay(5);
}
