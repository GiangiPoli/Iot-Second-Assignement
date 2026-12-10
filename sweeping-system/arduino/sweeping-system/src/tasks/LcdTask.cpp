#include "tasks/LcdTask.h"
#include <Arduino.h>
#include "config.h"

#define LCD_COLS 20

LcdTask::LcdTask(Lcd_I2C* lcd, Context* pContext):
    wasIdle(false), lcd(lcd), pContext(pContext) {}

void LcdTask::tick(){
    if (pContext->isIdle()) {
        if (!wasIdle) {
            lcd->clear();
            lcd->noDisplay();
            lcd->noBacklight();
            wasIdle = true;
        }
        return;
    }

    if (wasIdle) {
        lcd->display();
        lcd->backlight();
        wasIdle = false;
    }

    String st = pContext->isAlarm()    ? "ALARM"
              : pContext->isPreAlarm() ? "PRE-ALARM"
              :                          "WORKING";

    int s = pContext->getSector();
    float d = pContext->getDistance(s);

    printLine(0, "Stato: " + st);
    if (pContext->isAlarm()) {
        printLine(1, "Controllo: POT");
    }  
 
    printLine(1, "Settore: " + String(s + 1) + "/" + String(N));
    printLine(2, d == NO_OBJ_DETECTED ? String("Nessun oggetto")
                                          : "Dist: " + String(d, 2) + " m");
}

/* Scrive una riga intera: riempie con spazi per cancellare il testo
   precedente e taglia a 20 caratteri, perché su un 20x4 il testo che
   sfora dalla riga 0 finisce sulla riga 2 (e dalla 1 sulla 3). */
void LcdTask::printLine(int row, String text){
    while (text.length() < LCD_COLS) text += ' ';
    lcd->setCursor(0, row);
    lcd->print(text.substring(0, LCD_COLS));
}