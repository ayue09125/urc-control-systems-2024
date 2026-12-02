#include <libhal/adc.hpp>
#include <libhal/pointers.hpp>
#include <libhal-util/serial.hpp>


#include <current_sensor.hpp>
#include <resource_list.hpp>


using namespace std::chrono_literals;
namespace sjsu::perseus {
void application()
{
  auto clock = resources::clock();
  auto terminal = resources::console();
  auto current_sensor_adc = resources::adc_gate_a();
  auto h_bridge = resources::h_bridge();
  auto current_sensor = drivers::current_sensor(current_sensor_adc);
  
  while (true) {
    hal::print<120>(*terminal, "\n Decreasing power to 0.1\n\n");
    
    h_bridge->power(0.1);
    for(int i = 0; i < 40; i++) {
      float current = current_sensor.read_current();
      float sensor_voltage = current_sensor.read_sensor_voltage();

      hal::print<120>(*terminal, 
        "Sensor Current: %f  Sensor Voltage: %f  ADC Value: %f\n",
        current, sensor_voltage, current_sensor_adc->read());

      hal::delay(*clock, 50ms);
    }

    hal::print<120>(*terminal, "\nIncreasing power to 0.8\n\n");
    h_bridge->power(0.8);
    for(int i = 0; i < 40; i++) {
      float current = current_sensor.read_current();
      float sensor_voltage = current_sensor.read_sensor_voltage();

      hal::print<120>(*terminal, 
        "Sensor Current: %f  Sensor Voltage: %f  ADC Value: %f\n",
        current, sensor_voltage, current_sensor_adc->read());

      hal::delay(*clock, 50ms);

      
    }
  }
  
}
}