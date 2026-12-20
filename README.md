# ESP32 Smart EV Battery Management & 3S Cell Monitoring (BMS) Node

Starter firmware and precision resistor-tap divider math for a **3S Lithium-Ion (18650) EV Battery Management System (BMS) diagnostic node** tracking individual cell voltages (`Cell 1`, `Cell 2`, `Cell 3`), cell imbalance (`ΔV`), pack current via **INA219**, NTC pack temperature, and automatic over-discharge / thermal relay protection.

- **Full Hardware Kit & Viva Pack:** https://aveshtech.in/projects/smart-ev-battery-management-bms-node/
- **Kit Options:** Complete DIY Kit (₹5,649) or Fully Assembled & Bench-Tested (+₹899 → ₹6,548)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | ESP32 DevKit v1 | Wi-Fi + BLE telemetry controller |
| 1 | 3S 18650 Battery Pack Test Bank + Holder | 11.1V nominal / 12.6V full 3-cell test array |
| 1 | INA219 I2C Current & Voltage Sensor | High-side shunt current & power telemetry |
| 1 | 0.1% Precision Resistor Divider Tap Matrix | Scales 4.2V / 8.4V / 12.6V taps safely under 3.3V ADC |
| 2 | 10kΩ NTC Cell Thermistors + Cutoff Relay + OLED | Thermal runaway monitor & load isolation |

## Precision Voltage Tap Dividers (ESP32 ADC1)

| Tap Node | Max Voltage | Divider (`R_top` / `R_bot`) | ESP32 Pin |
| :--- | :---: | :---: | :---: |
| `V1` (Cell 1) | `4.2V` | `10kΩ / 20kΩ` (`×1.5`) | `GPIO 34` |
| `V2` (Cell 1+2) | `8.4V` | `20kΩ / 10kΩ` (`×3.0`) | `GPIO 35` |
| `V3` (Full 3S Pack) | `12.6V` | `39kΩ / 10kΩ` (`×4.9`) | `GPIO 32` |
| NTC Thermistor | `3.3V` | `10kΩ` series divider | `GPIO 33` |
| Protection Relay | `5V` | High-side load disconnect | `GPIO 26` |

---

## About Avesh Technologies

Engineered and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & R&D electronics lab crafting optical 3D shadow projection lamps, custom 3D printed functional enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT project kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & AIoT Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Bench Tests & Lamp Demos:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
