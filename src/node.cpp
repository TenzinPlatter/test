#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "maritime_joystick_msgs/msg/joy_with_info.hpp"

using namespace std::chrono_literals;

class MinimalPublisher : public rclcpp::Node
{
  public:
    MinimalPublisher()
    : Node("minimal_publisher")
    {
      this->declare_parameter<std::string>("control_unit_id", "control_unit_0");
      this->declare_parameter<std::string>("device_id", "device_0");

      control_unit_id_ = this->get_parameter("control_unit_id").as_string();
      device_id_ = this->get_parameter("device_id").as_string();

      publisher_ = this->create_publisher<maritime_joystick_msgs::msg::JoyWithInfo>("topic", 10);
      timer_ = this->create_wall_timer(
        500ms, std::bind(&MinimalPublisher::timer_callback, this));

      RCLCPP_INFO(this->get_logger(), "Starting publisher: control_unit_id='%s' device_id='%s'",
        control_unit_id_.c_str(), device_id_.c_str());
    }

  private:
    void timer_callback()
    {
      auto message = maritime_joystick_msgs::msg::JoyWithInfo();
      message.info.control_unit_id = control_unit_id_;
      message.info.device_id = device_id_;
      publisher_->publish(message);
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<maritime_joystick_msgs::msg::JoyWithInfo>::SharedPtr publisher_;
    std::string control_unit_id_;
    std::string device_id_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MinimalPublisher>());
  rclcpp::shutdown();
  return 0;
}
