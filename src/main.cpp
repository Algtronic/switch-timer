#include "Arduino.h"
#include "LCD_menu.h"
#include "LiquidCrystal.h"
#include "Condition_switcher.h"
#include "Timer_data.h"

#define BTN_PAUSE 3
#define BTN_PLAY 2
#define BTN_L 5
#define BTN_R 6
Button btn_r(BTN_R);
Button btn_l(BTN_L);
Button btn_pause(BTN_PAUSE);
Button btn_play(BTN_PLAY);

#define rs 14
#define en 15
#define d4 16
#define d5 17
#define d6 18
#define d7 19
LiquidCrystal LCD(rs, en, d4, d5, d6, d7);

Timer_data data;
LCD_menu menu(LCD, data);
Condition_switcher switcher(data, btn_r, btn_l, btn_pause, btn_play);




void setup()
{
    btn_pause.setBtnLevel(HIGH);
    LCD.begin(16,2);
    LCD.clear();
    switcher.begin();
    Serial.begin(9600);
}
void loop()
{
    switcher.handle();
    menu.handle();
}