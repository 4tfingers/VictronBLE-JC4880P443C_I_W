#pragma once
#include <Arduino.h>

// 1. Replace with your Victron device MACs & 32-char keys
// VanMainCharger15A
const char* CHARGE_MAC = "A0:B1:C2:D3:E4:F5";
const char* CHARGE_KEY = "56abec15e01b12345662748a060f272e";

// VanMainBMV         
const char* SHUNT_MAC = "A0:B1:C2:D3:E4:F5";
const char* SHUNT_KEY = "0d1b79c0f2e689e1234567821d77dc33";

// VanMainOrion
const char* ORION_MAC = "A0:B1:C2:D3:E4:F5";
const char* ORION_KEY = "3aef1aad4a62a4123452bf8a7fbca6c4";

// VanMainSolar
const char* SOLAR_MAC = "A0:B1:C2:D3:E4:F5";
const char* SOLAR_KEY = "284640675a02123456b5b4da59759cef";

// VanMinorSolar
const char* MINOR_SOLAR_MAC = "A0:B1:C2:D3:E4:F5";
const char* MINOR_SOLAR_KEY = "8ba502b7498212187123456f28f5c262";

// 2. Thread-safe bridge between BLE scan task and LVGL loop()
struct SystemState {
    // SmartShunt
    float battV = 0.0f;
    float battA = 0.0f;
    float battSOC = 0.0f;
    uint16_t timeRemaining = 0xFFFF;
    bool shuntUpdated = false;

    // SmartSolar MPPT
    float solarW = 0.0f;
    float solarV = 0.0f;
    float solarA = 0.0f;
    uint16_t solarYieldWh = 0;
    uint8_t solarState = 0;
    bool solarUpdated = false;

    // Orion DC-DC
    float orionInV = 0.0f;
    float orionOutV = 0.0f;
    float orionOutA = 0.0f;
    uint8_t orionState = 0;
    bool orionUpdated = false;

    // Blue Smart AC Charger (VanMainCharger15A)
    float acV = 0.0f;
    float acA = 0.0f;
    uint8_t acState = 0;
    bool acUpdated = false;

    // VanMinorSolar (SmartSolar MPPT 75/15 - Isolated Battery)
    float minorSolarW = 0.0f;
    float minorBattV = 0.0f;
    float minorBattA = 0.0f;
    uint16_t minorYieldWh = 0;
    uint8_t minorState = 0;
    bool minorUpdated = false;
};


extern SystemState sys;
