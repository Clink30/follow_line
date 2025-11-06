#ifndef LINE_FOLLOWER_H
#define LINE_FOLLOWER_H

#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <geometry_msgs/Twist.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class LineFollower
{
public:
    LineFollower(ros::NodeHandle& nh);
    void imageCallback(const sensor_msgs::ImageConstPtr& msg);
private:
    ros::NodeHandle& nh_;
    ros::Subscriber image_sub_;
    ros::Publisher cmd_pub_;
};

#endif // LINE_FOLLOWER_H