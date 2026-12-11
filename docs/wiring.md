# Wiring

| Component pin | Uno connection |
|---|---|
| OLED SDA | A4 |
| OLED SCK/SCL | A5 |
| OLED VDD | 3.3 V |
| OLED GND | GND |
| DS1302 CLK | D5 |
| DS1302 DAT | D6 |
| DS1302 RST/CE | D7 |
| DS1302 VCC / GND | 5 V / GND |
| STOP button | D2 to GND |
| RESET UI button | D3 to GND |
| Active buzzer S / + / - | D8 / 5 V / GND |
| Diagnostic LED | LED_BUILTIN (Uno D13) |

Buttons use INPUT_PULLUP. RESET here is a UI input, distinct from the board's hardware reset button. ThreeWire argument order is DAT, CLK, RST: (6, 5, 7). DS1302 does not share the OLED I2C bus.

Disconnect USB/power before wiring. Keep 3.3 V and 5 V rails separate and grounds common. Check split breadboard rails and secure loose ground wires. Use the confirmed three-pin active HIGH buzzer module; do not substitute a bare buzzer as a GPIO load without assessing its current and driver requirements.

The OLED operated at 3.3 V, but its exact module voltage tolerance and I2C level compatibility were not established from the photos. A working display is not proof of 5 V tolerance. Confirm module specifications and use suitable level translation when needed. Verify the RTC battery type against the actual module and any charging circuit; no battery charging configuration is enabled by this sketch.
