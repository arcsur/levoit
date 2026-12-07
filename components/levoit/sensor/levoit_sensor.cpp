#include "levoit_sensor.h"
#include "../levoit.h"



namespace esphome
{
  namespace levoit_component
  {

    static const char *const TAG = "levoit.sensor";

    void LevoitSensor::setup() {
      switch (this->type_) {
        case SensorType::FILTER_LIFE_LEFT:
        case SensorType::FILTER_RUNTIME_HOURS:
          this->set_accuracy_decimals(1);
          break;
        case SensorType::FILTER_USED_CADR:
          this->set_accuracy_decimals(0);
          break;
        default:
          break;
      }
    }
    void LevoitSensor::dump_config() { LOG_SENSOR("", "Levoit Sensor", this); }



  } // namespace levoit_component
} // namespace esphome
