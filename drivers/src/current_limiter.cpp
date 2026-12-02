// #include <cmath>

// #include <current_limiter.hpp>
// #include <libhal/error.hpp>

// namespace sjsu::drivers {

// current_limiter::current_limiter(
//   hal::v5::strong_ptr<hal::adc> p_current_sensor,
//   hal::v5::strong_ptr<hal::motor> p_motor,
//   settings p_settings)
//     : m_current_sensor(std::move(p_current_sensor)),
//       m_motor(std::move(p_motor)),
//       m_settings(std::move(p_settings)),
//       m_zero_current_voltage(p_settings.sensor_supply_volts / 2.0f)
// {
//   if (m_settings.adc_reference_volts <= 0.0f ||
//       m_settings.sensor_supply_volts <= 0.0f ||
//       m_settings.sensitivity_volts_per_amp <= 0.0f)
//   {
//     hal::safe_throw(hal::argument_out_of_domain_error(this));
//   }
  
//   disable_power();
// }



// float current_limiter::read_sensor_voltage() const
// {
//   return m_current_sensor->read_voltage() * m_settings.adc_reference_volts;
// }

// float current_limiter::read_current() const
// {
//   return (read_sensor_voltage() - m_zero_current_voltage) /
//           m_settings.sensitivity_volts_per_amp;
// }

// current_limiter::readings current_limiter::set_power(float p_requested_power)
// {
//   m_applied_power = p_requested_power * m_power_scale;
//   float const sensor_voltage = read_sensor_voltage();

//   float const current_amps = (sensor_voltage - m_zero_current_voltage) /
//                         m_settings.sensitivity_volts_per_amp;

//   bool const at_or_above_limit = (std::fabs(current_amps) >= m_settings.current_limit_amps);

//   return readings{
//     .sensor_voltage = sensor_voltage,
//     .current_amps = current_amps,
//     .requested_power = m_applied_power,
//     .applied_power = m_applied_power,
//     .power_scale = m_power_scale,
//     .at_or_above_limit = at_or_above_limit,
//     .current_limited = at_or_above_limit 
//   };
// }

// void current_limiter::stop()
// {
//   m_motor->set_power(0.0f);
//   m_applied_power = 0.0f;
// }

// void current_limiter::reset_derating()
// {
//   m_power_scale = 1.0f;
//   stop();
// }

// float current_limiter::applied_power()
// {
//   return m_applied_power;
// }

// float current_limiter::power_scale()
// {
//   return m_power_scale;
// }


// } // namespace sjsu::drivers