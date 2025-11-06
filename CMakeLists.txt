cmake_minimum_required(VERSION 3.0.2)
project(line_maze_ros)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  rospy
  std_msgs
  geometry_msgs
  sensor_msgs
  cv_bridge
  image_transport
)

find_package(OpenCV REQUIRED)

catkin_package()

include_directories(
  ${catkin_INCLUDE_DIRS}
  ${OpenCV_INCLUDE_DIRS}
)

add_executable(line_follower_node 
              src/line_follower.cpp
              src/LineFollower/LineFollower.cpp
              ) 
target_link_libraries(line_follower_node
  ${catkin_LIBRARIES}
  ${OpenCV_LIBRARIES}
)
