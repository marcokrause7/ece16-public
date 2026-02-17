#include "Wire.h"
#include "U8x8lib.h"

// OLED setup (you might need to specify pins: 22, 23 for ESP32 boards)
U8X8_SSD1306_128X32_UNIVISION_HW_I2C oled(U8X8_PIN_NONE);

// OLED refresh timing
const int MAX_REFRESH = 1000;
unsigned long lastClear = 0;

void setupDisplay() {
    oled.begin();                    // Start OLED
    oled.setPowerSave(0);           // Keep it awake
    oled.setFont(u8x8_font_amstrad_cpc_extended_r);  // Choose font
    oled.setCursor(0, 0);           // Top-left
}

void writeDisplay(const char * message, int row, bool erase) {
    unsigned long now = millis();
    if (erase && (now - lastClear >= MAX_REFRESH)) {
        oled.clearDisplay();
        lastClear = now;
    }
    oled.setCursor(0, row);
    oled.print(message);
}

void writeDisplayCSV(String message, int commaCount) {
    int startIndex = 0;

    for (int i = 0; i <= commaCount; i++) {
        int index = message.indexOf(',', startIndex);
        if (index == -1) index = message.length();  // In case it’s the last substring
        String subMessage = message.substring(startIndex, index);
        startIndex = index + 1;
        writeDisplay(subMessage.c_str(), i, false);
    }
}