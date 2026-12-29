#ifndef TIMER_DATA_H
#define TIMER_DATA_H
#include "Arduino.h"
enum class Device_cond
{
    Stopped,
    Enabled,
    Paused
};
class Timer_data
{
public:
    Timer_data()
    {
        _condition = Device_cond::Stopped;
        _is_condition_switched = true;
    }
    void set_condition(Device_cond condition)
    {
        _condition = condition;
        _is_condition_switched = true;
    }
    void set_current_timer_delay(int current_delay){
        _is_time_updated = true;
        _current_delay = current_delay;
    }
    bool get_is_time_updated() {
        if (_is_time_updated)
        {
            _is_time_updated = false;
            return true;
        }
        return _is_time_updated;
    }
    Device_cond get_condition()
    {
        return _condition;
    }
    bool get_is_condition_switched()
    {
        if (_is_condition_switched)
        {
            _is_condition_switched = false;
            return true;
        }
        return _is_condition_switched;
    }
    void set_base_timer_delay(int base_timer_delay)
    {
        _is_time_updated = true;
        _base_timer_delay = base_timer_delay;
    }
    int get_base_timer_delay()
    {
        return _base_timer_delay;
    }
    int get_current_timer_delay()
    {
        return _current_delay;
    }

private:
    bool _is_condition_switched;
    bool _is_time_updated;
    Device_cond _condition;
    int _current_delay;
    int _base_timer_delay;
};
#endif