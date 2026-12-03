#include "Lcd_I2C.h"
/* Wiring: SDA => A4, SCL => A5 */
/* I2C address of the LCD: 0x27 */
/* Number of columns: 20 rows: 4 */


Lcd_I2C::Lcd_I2C() : LiquidCrystal_I2C(0x27, 20, 4) {};

void Lcd_I2C::setup() {
  this->init();
  this->backlight();
}