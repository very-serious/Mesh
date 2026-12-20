#pragma once
// Pin map for the Heltec Wireless Tracker (ESP32-S3FN8 + SX1262 + UC6580).
// Taken from Heltec's board files and the Meshtastic variant definitions.

#if !defined(TRACKER_V10) && !defined(TRACKER_V11)
#define TRACKER_V11
#endif

// SX1262 LoRa
#define PIN_LORA_SCK    9
#define PIN_LORA_MISO   11
#define PIN_LORA_MOSI   10
#define PIN_LORA_CS     8
#define PIN_LORA_RST    12
#define PIN_LORA_DIO1   14
#define PIN_LORA_BUSY   13
#define LORA_TCXO_V     1.8f

// UC6580 GNSS (pins as seen from the ESP32)
#define PIN_GPS_RX      33   // ESP32 receives here (GNSS TX)
#define PIN_GPS_TX      34   // ESP32 transmits here (GNSS RX)
#define PIN_GPS_RESET   35   // active LOW
#define GPS_BAUD        115200

// ST7735S 0.96" 160x80 TFT
#define PIN_TFT_CS      38
#define PIN_TFT_RST     39
#define PIN_TFT_DC      40
#define PIN_TFT_SCLK    41
#define PIN_TFT_MOSI    42

// Misc
#define PIN_LED         18
#define PIN_BUTTON      0
#define PIN_VBAT        1
#define VBAT_MULTIPLIER (4.9f * 1.045f)
#define PIN_VEXT        3    // switched 3.3 V rail (GNSS, TFT, LED)

#if defined(TRACKER_V11)
  #define VEXT_ON         HIGH
  #define PIN_TFT_BL      21
  #define PIN_ADC_CTRL    2    // enables battery voltage divider (V1.1 only)
#else // TRACKER_V10
  #define VEXT_ON         LOW
  #define PIN_TFT_BL      45
  #define PIN_GPS_EN      37   // active LOW
  #define PIN_TFT_VCTRL   46   // active LOW
#endif
