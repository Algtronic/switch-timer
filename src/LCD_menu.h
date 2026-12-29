#ifndef LCD_MENU_H
#define LCD_MENU_H
#include "LiquidCrystal.h"
#include "Timer_data.h"
class LCD_menu
{
public:
    LCD_menu(LiquidCrystal &LCD, Timer_data &data) : _LCD(LCD), _data(data)
    {
    }

    void handle()
    {
        if (_data.get_is_condition_switched())
        {
            if (_data.get_condition() == Device_cond::Stopped)
            {
                stopped_status_menu();
            }
            if (_data.get_condition() == Device_cond::Enabled)
            {
                loop_status_menu();
            }
            if (_data.get_condition() == Device_cond::Paused)
            {
                paused_status_menu();
            }
        }
        if (_data.get_is_time_updated())
        {
            update();
        }
    }

private:
    void time_template()
    {
        _LCD.setCursor(4, 1);
        _LCD.print(_data.get_base_timer_delay());
        _LCD.print(" => ");
        _LCD.print(_data.get_current_timer_delay());
    }
    void stopped_status_menu()
    {
        _LCD.clear();
        _LCD.setCursor(4, 0);
        _LCD.print("SET TIME");
        time_template();
    }
    void loop_status_menu()
    {
        _LCD.clear();
        _LCD.setCursor(2, 0);
        _LCD.print("TIMER ONLINE");
        time_template();
    }
    void paused_status_menu()
    {
        _LCD.clear();
        _LCD.setCursor(2, 0);
        _LCD.print("TIMER PAUSED");
        time_template();
    }
    void update()
    {
        _LCD.setCursor(4, 1);
        _LCD.print("           ");
        time_template();
    }
    LiquidCrystal &_LCD;
    Timer_data &_data;
    uint32_t _lcd_delay = 0;
};
#endif