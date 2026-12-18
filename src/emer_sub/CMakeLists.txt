cmake_minimum_required(VERSION 3.8)
project(emer_sub)

enable_language(CXX)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED on)

set(USB_SERIAL
  ../usbSerial/usbSerial.cpp
)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp)
find_package(std_msgs)

add_executable(emer_sub
  src/C++/emer_sub_main.cpp
  src/C++/emer_sub.cpp
  ${USB_SERIAL}
)

ament_target_dependencies(emer_sub
  rclcpp
  std_msgs
)

install(TARGETS
  emer_sub
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
