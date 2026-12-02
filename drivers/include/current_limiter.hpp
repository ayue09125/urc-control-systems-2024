// #pragma once

// #include <cstddef>
// #include <libhal/adc.hpp>
// #include <libhal/output_pin.hpp>
// #include <libhal/pointers.hpp>


// namespace sjsu::drivers {

// class current_limiter
// {
// public:
//   struct settings
//   {
//     float adc_reference_volts = 3.3f;
//     float sensor_supply_volts = 3.3f;

//     // CC6920BSO-5A: 264 mV/A = 0.264 V/A.
//     float sensitivity_volts_per_amp = 0.264f;

//     // Begin reducing the motor command at this absolute current.
//     float current_limit_amps = 4.0f;
//     // Permit power recovery only after current falls below this value. This
//     // hysteresis prevents rapid increase/decrease around the limit.
//     float release_current_amps = 3.5f;

//     // Amount by which the scale changes on each set_power() call. These values
//     // are per update, so they should be selected together with the loop rate.
//     float reduction_step = 0.05f;
//     float recovery_step = 0.01f;

//     // The limiter never scales a nonzero command below this value. Set to 0.0f
//     // to allow the motor command to ramp all the way to zero.
//     float minimum_power_scale = 0.0f;
//   };

//   struct readings
//   {
//     float sensor_voltage = 0.0f;
//     float current_amps = 0.0f;
//     float requested_power = 0.0f;
//     float applied_power = 0.0f;
//     float power_scale = 1.0f;
//     bool at_or_above_limit = false;
//     bool current_limited = false;
//   };

//   current_limiter(
//     hal::v5::strong_ptr<hal::adc> p_current_sensor,
//     hal::v5::strong_ptr<hal::motor> p_motor,
//     settings p_settings);

  
  
//   readings set_power(float p_requested_power);

//   /** Command zero power without changing the current-derived scale. */
//   void stop();

//   /** Restore the power scale to 1.0 and leave the motor stopped. */
//   void reset_derating();

//   // /** @return the last power command sent to the motor */
//   // float applied_power() const;

//   // /** @return the current derating scale in the range [minimum, 1] */
//   // float power_scale() const;


// private:
//   hal::v5::strong_ptr<hal::adc> m_current_sensor;
//   hal::v5::strong_ptr<hal::motor> m_motor;
//   settings m_settings;
//   float m_zero_current_voltage;
//   float m_power_scale = 1.0f;
//   float m_applied_power = 0.0f;
// };

// } // namespace sjsu::drivers