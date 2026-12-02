

#include <current_sensor.hpp>


namespace sjsu::drivers {
  current_sensor::current_sensor(
    hal::v5::strong_ptr<hal::adc> p_current_sensor_adc
  ) : m_current_sensor_adc(std::move(p_current_sensor_adc)) {}

  float current_sensor::read_current() const
  {
    // Equation:
    // (sensor_voltage - zero_current_voltage) / sensitivity = current_amps
    return (read_sensor_voltage() - 1.65f) / 0.264f;
  }

  float current_sensor::read_sensor_voltage() const
  {
    // Equation:
    // sample * Vreference = Vinput
    return m_current_sensor_adc->read() * 3.3f; 
  }

} // namespace sjsu::drivers
