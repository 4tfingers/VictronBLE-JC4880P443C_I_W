#include <Arduino.h>
#include "config.h"
#include "ui.h"

// ESP32_S4_400X800.ino
SystemState sys;
VictronBLE victron;

void onVictronData(const VictronDevice* dev) {
    Serial.printf("RX: %s | Type: %d | RSSI: %d\n", dev->name, dev->deviceType, dev->rssi); // UNCOMMENT FOR DEBUG
    switch (dev->deviceType) {
        case DEVICE_TYPE_BATTERY_MONITOR:
            sys.battV = dev->battery.voltage;
            sys.battA = dev->battery.current;
            sys.battSOC = dev->battery.soc;
            sys.timeRemaining = dev->battery.remainingMinutes;
            sys.shuntUpdated = true;
            break;
 
        case DEVICE_TYPE_SOLAR_CHARGER: {
            bool isMinor = (strcasecmp(dev->mac, MINOR_SOLAR_MAC) == 0) || (strstr(dev->name, "Minor") != NULL);

            if (isMinor) {
               /* Serial.printf("\n=== MINOR SOLAR DEBUG ===\n"); // Debug info
                Serial.printf("Name: [%s] | MAC: [%s] (cfg: [%s])\n", dev->name, dev->mac, MINOR_SOLAR_MAC);
                Serial.printf("RSSI: %d dBm | State: %u\n", dev->rssi, dev->solar.chargeState);
                Serial.printf("Batt: %.2f V  %.2f A\n", dev->solar.batteryVoltage, dev->solar.batteryCurrent);
                Serial.printf("Solar: %.0f W | Yield: %u Wh\n", dev->solar.panelPower, dev->solar.yieldToday);
               */
                sys.minorSolarW  = dev->solar.panelPower;
                sys.minorBattV   = dev->solar.batteryVoltage;
                sys.minorBattA   = dev->solar.batteryCurrent;
                sys.minorYieldWh = dev->solar.yieldToday;
                sys.minorState   = dev->solar.chargeState;
                sys.minorUpdated = true;
            } else {
                /* Serial.printf("\n=== MAIN SOLAR DEBUG ===\n"); // Debug Info
                Serial.printf("Name: [%s] | MAC: [%s] (cfg: [%s])\n", dev->name, dev->mac, SOLAR_MAC);
                Serial.printf("RSSI: %d dBm | State: %u\n", dev->rssi, dev->solar.chargeState);
                Serial.printf("Batt: %.2f V  %.2f A\n", dev->solar.batteryVoltage, dev->solar.batteryCurrent);
                Serial.printf("Solar: %.0f W | Yield: %u Wh\n", dev->solar.panelPower, dev->solar.yieldToday);
                */
                sys.solarW       = dev->solar.panelPower;
                sys.solarV       = dev->solar.batteryVoltage;
                sys.solarA       = dev->solar.batteryCurrent;
                sys.solarYieldWh = dev->solar.yieldToday;
                sys.solarState   = dev->solar.chargeState;
                sys.solarUpdated = true;
            }
            break;
        }

        case DEVICE_TYPE_DCDC_CONVERTER:
            sys.orionInV = dev->dcdc.inputVoltage;
            sys.orionOutV = dev->dcdc.outputVoltage;
            sys.orionOutA = dev->dcdc.outputCurrent;
            sys.orionState = dev->dcdc.chargeState;
            sys.orionUpdated = true;
            break;

        case DEVICE_TYPE_AC_CHARGER: {
            const auto& ac = dev->acCharger;
            sys.acV       = ac.voltage1;
            sys.acA       = ac.current1;
            sys.acState   = ac.chargeState;
            sys.acUpdated = true;
            break;
        }

        default:
            break;
    }
}

void setup() {
    Serial.begin(115200);

    Serial.setDebugOutput(true); // <-- Routes all ESP_LOGI / ESP_LOGE / assert messages to USB Serial!
    delay(2000);
    Serial.println("=== SETUP START ===");
    Serial.flush();
    Serial.println("Starting display init...");
    Serial.flush();

    initDisplayAndLVGL();

    Serial.println("=== SETUP DONE ===");
    Serial.flush();

    victron.begin(10);
    victron.setMinInterval(1000);
    victron.setCallback(onVictronData);

    victron.addDevice("VanMainBMV",        SHUNT_MAC,       SHUNT_KEY,       DEVICE_TYPE_BATTERY_MONITOR);
    victron.addDevice("VanMainSolar",      SOLAR_MAC,       SOLAR_KEY,       DEVICE_TYPE_SOLAR_CHARGER);
    victron.addDevice("VanMainOrion",      ORION_MAC,       ORION_KEY,       DEVICE_TYPE_DCDC_CONVERTER);
    victron.addDevice("VanMainCharger15A", CHARGE_MAC,      CHARGE_KEY,      DEVICE_TYPE_AC_CHARGER);
    victron.addDevice("VanMinorSolar",     MINOR_SOLAR_MAC, MINOR_SOLAR_KEY, DEVICE_TYPE_SOLAR_CHARGER);

    
}


void loop() {
    victron.loop();
    refreshUI();
    delay(30);
}

