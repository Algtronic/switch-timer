#ifndef CONDITION_SWITCHER_H
#define CONDITION_SWITCHER_H

#include "Timer_data.h"
#include "EncButton.h"

#define POWER_MOS 8
class Condition_switcher
{
public:
    Condition_switcher(Timer_data &data,
                       Button &btn_r, Button &btn_l, Button &btn_pause, Button &btn_play)
        : _data(data), _btn_r(btn_r), _btn_l(btn_l), _btn_pause(btn_pause), _btn_play(btn_play)
    {
    }
    void begin()
    {
        pinMode(POWER_MOS, OUTPUT);
        _condition = Device_cond::Stopped;
        _base_timer_delay = 10;
        _base_press_delay_millis = 2000;
        _data.set_base_timer_delay(_base_timer_delay);
        _data.set_current_timer_delay(_current_timer_delay);
    }
    void handle()
    {
        if (_condition == Device_cond::Stopped)
        {
            Serial.print('s');
            if (check_enabled())
            {
                enable();
            }
            stopped_routine();
        }
        if (_condition == Device_cond::Paused)
        {
            Serial.print('p');
            if (check_enabled())
            {
                unpause();
            }
            stopped_routine();
            
        }
        if (_condition == Device_cond::Enabled)
        {
            Serial.print('e');
            check_paused();
            enabled_routine();
        }
    }

private:
    void check_paused()
    {
        if (_btn_pause.tick())
        {
            if (_btn_pause.click() || _btn_pause.hold())
            {
                if (_is_pressed)
                {
                    release();
                    enable();
                }
                _condition = Device_cond::Paused;
                _data.set_condition(_condition);
            }
        }
    }
    bool check_enabled()
    {
        if (_btn_play.tick())
        {
            if (_btn_play.click() || _btn_play.hold())
            {
                return true;
            }
        }
        return false;
    }
    void enable()
    {
        _condition = Device_cond::Enabled;
        _data.set_condition(_condition);
        _current_timer_delay = _base_timer_delay;
        _data.set_current_timer_delay(_current_timer_delay);
        _time = millis();
    }
    void unpause()
    {
        _condition = Device_cond::Enabled;
        _data.set_condition(_condition);
        _time = millis();
    }
    void enabled_routine()
    {
        if (millis() - _time > 1000 && _current_timer_delay != 0)
        {
            _time = millis();
            _current_timer_delay--;
            _data.set_current_timer_delay(_current_timer_delay);
        }
        if (_current_timer_delay == 0 && !_is_pressed)
        {
            _is_pressed = press();
            _data.set_current_timer_delay(_current_timer_delay);
        }
        if (millis() - _time > _base_press_delay_millis && _is_pressed)
        {
            _is_pressed = release();
            _time = millis();
            _current_timer_delay = _base_timer_delay;
            _data.set_current_timer_delay(_current_timer_delay);
        }
    }
    void stopped_routine()
    {

        if (_btn_l.tick())
        {
            if (_btn_l.click())
            {
                _base_timer_delay--;
                if (_base_timer_delay < 0)
                {
                    _base_timer_delay = 0;
                }
                _data.set_base_timer_delay(_base_timer_delay);
            }
        }
        if (_btn_r.tick())
        {
            if (_btn_r.click())
            {
                _base_timer_delay++;
                if (_base_timer_delay > 99)
                {
                    _base_timer_delay = 99;
                }
                _data.set_base_timer_delay(_base_timer_delay);
            }
        }
    }
    bool press()
    {

        digitalWrite(POWER_MOS, HIGH);
        return true;
    }
    bool release()
    {

        digitalWrite(POWER_MOS, LOW);
        return false;
    }
    Timer_data &_data;
    Device_cond _condition;
    uint32_t _base_press_delay_millis;
    int _base_timer_delay;
    int _current_timer_delay;
    uint32_t _time;
    bool _is_pressed = false;
    Button &_btn_r;
    Button &_btn_l;
    Button &_btn_pause;
    Button &_btn_play;
};
#endif