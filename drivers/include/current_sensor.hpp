#pragma once

#include <libhal/adc.hpp>
#include <libhal/pointers.hpp>

namespace sjsu::drivers {

class current_sensor
{
public:
  current_sensor(hal::v5::strong_ptr<hal::adc> p_current_sensor_adc);

  [[nodiscard]] float read_current() const;
  [[nodiscard]] float read_sensor_voltage() const;

private:
  hal::v5::strong_ptr<hal::adc> m_current_sensor_adc;  
};

} // namespace sjsu::drivers