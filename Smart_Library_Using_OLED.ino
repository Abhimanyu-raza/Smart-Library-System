 #include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MFRC522.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// RFID
#define SS_PIN 10
#define RST_PIN 9
MFRC522 rfid(SS_PIN, RST_PIN);

// Book icon (16x16)
const unsigned char book_icon [] PROGMEM = {
  0x0F, 0xF8,
  0x10, 0x04,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x20, 0x02,
  0x10, 0x04,
  0x0F, 0xF8,
  0x00, 0x00,
  0x00, 0x00
};

// MUX select pins
const int S1 = 2;
const int S2 = 3;
const int S3 = 4;

// MUX signal pin
const int muxSIG = A0;
const int irThreshold = 500;

String slotStatus[2] = {"", ""};

String getBookTitle(String uid) {
   if (uid == "F3673927") return "Book A";
  if (uid == "C9168C3F") return "Book B";
  return "Unknown";
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);

  display.setRotation(2); // 🔄 Rotate OLED display 180 degrees
   
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Smart Bookshelf");
  display.display();
  delay(1000);
}

void loop() {
  for (int i = 0; i < 2; i++) {
    selectMUXChannel(i);
    delay(10);
    int irValue = analogRead(muxSIG);

    if (irValue < irThreshold) {
      if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
        String uid = "";
        for (byte j = 0; j < rfid.uid.size; j++) {
          uid += String(rfid.uid.uidByte[j], HEX);
        }
        uid.toUpperCase();
        slotStatus[i] = getBookTitle(uid);
        rfid.PICC_HaltA();
        rfid.PCD_StopCrypto1();
      }
    } else {
      slotStatus[i] = "Empty"; 
    }
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Slot 1: ");
  display.println(slotStatus[0]);

  display.setCursor(0, 20);
  display.print("Slot 2: ");
  display.println(slotStatus[1]);

  display.display();
  delay(1000); // refresh every second
}

void selectMUXChannel(int ch) {
  digitalWrite(S1, bitRead(ch, 0));
  digitalWrite(S2, bitRead(ch, 1));
  digitalWrite(S3, LOW);
}
