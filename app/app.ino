#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ArduinoJson.h>
#include <ezButton.h>
#include <Fonts/FreeSans9pt7b.h>
#include <wordwrap.h>

// WiFi
const char* ssid = "yourssid";
const char* password = "yourpassword";

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Button pin
ezButton button(18);

// Text display
void drawWrappedText(String text) {
  display.clearDisplay();
  display.setCursor(0, 0);
  String lineText = wordwrap.wrap(text, 27);
  display.println(lineText);

  display.display();
}

// Fetch joke function
void fetchJoke() {
  drawWrappedText("Loading joke...");

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient https;
  https.begin(client, "https://icanhazdadjoke.com/");
  https.addHeader("Accept", "application/json");

  int httpCode = https.GET();

  if (httpCode > 0) {
    String payload = https.getString();

    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload);

    String joke = doc["joke"];
    String refinedJoke = "";
    for(int i = 0; i < joke.length(); i++){
      if(isAscii(joke[i]))
      refinedJoke+=joke[i];
    }
    refinedJoke.replace("\n", "");
    drawWrappedText(refinedJoke);
  } else {
    drawWrappedText("HTTP Error");
  }

  https.end();
}

void setup() {
  Serial.begin(115200);

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true)
      ;
  }

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  drawWrappedText("Connecting WiFi...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  drawWrappedText("Press button for joke");
}

void loop() {
  button.loop();  // MUST call the loop() function first
  if (button.isPressed())
    fetchJoke();

  if (button.isReleased())
    Serial.println("The button is released");
}