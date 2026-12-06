#include <libhal/adc.hpp>
#include <libhal/pointers.hpp>
#include <libhal-util/serial.hpp>


#include <current_sensor.hpp>
#include <libhal/steady_clock.hpp>
#include <resource_list.hpp>



using namespace std::chrono_literals;
namespace sjsu::perseus {

struct averages {
  double current_avg = 0;
  double sensor_voltage_avg = 0;
  double adc_avg = 0;
};

averages measure_current(
  drivers::current_sensor& current_sensor, hal::strong_ptr<hal::adc> current_sensor_adc,
  hal::strong_ptr<hal::serial> terminal, hal::strong_ptr<hal::steady_clock> clock,
  int us_delay, int seconds);

void application()
{
  auto clock = resources::clock();
  auto terminal = resources::console();
  auto current_sensor_adc = resources::adc_gate_a();
  auto h_bridge = resources::h_bridge();
  auto current_sensor = drivers::current_sensor(current_sensor_adc);
  
  std::array<averages, 10> low_averages;
  std::array<averages, 10> high_averages;
  int average_index = 0;
  for (int us_delay = 10000; us_delay > 0; us_delay -= 1000) {
    hal::print<120>(*terminal, "\nMeasuring current with %d us delay for 2 seconds each for 0.1 and 0.7 power\n\n", us_delay);
    hal::print<120>(*terminal, "\n  Decreasing power to 0.1\n\n");
    
    h_bridge->power(0.1);
    low_averages[average_index] = measure_current(current_sensor, current_sensor_adc, terminal, clock, us_delay, 2);

    hal::print<120>(*terminal, "\n  Increasing power to 0.7\n\n");
    h_bridge->power(0.7);
    high_averages[average_index] = measure_current(current_sensor, current_sensor_adc, terminal, clock, us_delay, 2);
    average_index++;
  }

  h_bridge->power(0.0);
  hal::print<120>(*terminal, "\nDone measuring current\n");

  hal::print<120>(*terminal, "\nLow Power Averages:\n");
  for (int i = 0; i < average_index; i++) {
    hal::print<120>(*terminal, "Delay: %d us  Current: %f  Sensor Voltage: %f  ADC Value: %f\n",
      10000 - i * 1000, low_averages[i].current_avg, low_averages[i].sensor_voltage_avg, low_averages[i].adc_avg);
  }
  hal::print<120>(*terminal, "\nHigh Power Averages:\n");
  for (int i = 0; i < average_index; i++) {
    hal::print<120>(*terminal, "Delay: %d us  Current: %f  Sensor Voltage: %f  ADC Value: %f\n",
      10000 - i * 1000, high_averages[i].current_avg, high_averages[i].sensor_voltage_avg, high_averages[i].adc_avg);
  }
  
}

averages measure_current(
  drivers::current_sensor& current_sensor, hal::strong_ptr<hal::adc> current_sensor_adc,
  hal::strong_ptr<hal::serial> terminal, hal::strong_ptr<hal::steady_clock> clock,
  int us_delay, int seconds)
{
  double current_sum = 0, sensor_voltage_sum = 0, adc_sum = 0;

  int loops = seconds * 1000000 / us_delay;
  for(int i = 0; i < loops; i++) {
      float current = current_sensor.read_current();
      float sensor_voltage = current_sensor.read_sensor_voltage();

      hal::print<120>(*terminal, 
        "Sensor Current: %f  Sensor Voltage: %f  ADC Value: %f\n",
        current, sensor_voltage, current_sensor_adc->read());

      current_sum += current;
      sensor_voltage_sum += sensor_voltage;
      adc_sum += current_sensor_adc->read();

      hal::delay(*clock, us_delay * 1us);
  }
  double current_avg = current_sum / loops;
  double sensor_voltage_avg = sensor_voltage_sum / loops;
  double adc_avg = adc_sum / loops;
  hal::print<120>(*terminal,
    "\nAverage Sensor Current: %f  Average Sensor Voltage: %f  Average ADC Value: %f\n\n\n",
    current_avg, sensor_voltage_avg, adc_avg);
  return {.current_avg = current_avg, .sensor_voltage_avg = sensor_voltage_avg, .adc_avg = adc_avg};
}
}