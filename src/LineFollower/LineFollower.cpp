#include "LineFollower.h"

LineFollower::LineFollower(ros::NodeHandle &nh) : nh_(nh)
{
    image_sub_ = nh_.subscribe("/camera/image_raw", 1, &LineFollower::imageCallback, this);
    cmd_pub_ = nh_.advertise<geometry_msgs::Twist>("/cmd_vel", 1);
}

void LineFollower::imageCallback(const sensor_msgs::ImageConstPtr &msg)
{
    cv_bridge::CvImagePtr cv_ptr;
    try
    {
        // ROS 图像转 OpenCV 格式
        cv_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
    }
    catch (cv_bridge::Exception &e)
    {
        ROS_ERROR("cv_bridge exception: %s", e.what());
        return;
    }
    cv::Mat frame = cv_ptr->image;
    int height = frame.rows;
    int width = frame.cols;

    // 裁剪下方 ROI
    int descentre = 220;
    int rows_to_watch = 20;
    int y_start = height / 2 + descentre;
    int y_end = y_start + rows_to_watch;
    if (y_end > height)
    {
        y_end = height;
    }

    cv::Mat crop = frame(cv::Range(y_start, y_end), cv::Range(0, width));
    cv::Mat hsv;
    cvtColor(crop, hsv, cv::COLOR_BGR2HSV);

    cv::Scalar lower_white(0, 0, 200);
    cv::Scalar upper_white(180, 30, 255);

    cv::Mat mask;
    inRange(hsv, lower_white, upper_white, mask);
    // 计算质心
    cv::Moments M = cv::moments(mask, false);
    geometry_msgs::Twist cmd_vel_msg;
    if (M.m00 > 0)
    {
        int cx = int(M.m10 / M.m00);
        int cy = int(M.m01 / M.m00);

        // 绘制质心
        circle(crop, cv::Point(cx, cy), 5, cv::Scalar(0, 0, 255), -1);

        // 计算偏差并控制
        float error_x = cx - width / 2.0;
        cmd_vel_msg.linear.x = 0.3;
        cmd_vel_msg.angular.z = -error_x / 100.0;

        ROS_INFO("Line detected: cx=%d, error=%.2f", cx, error_x);
    }
    else
    {
        // 没检测到白线时原地旋转
        ROS_INFO("Finding target...");
        cmd_vel_msg.linear.x = 0.0;
        cmd_vel_msg.angular.z = 1.0;
    }
    cmd_pub_.publish(cmd_vel_msg);

    cv::Mat res;
    cv::bitwise_and(crop, crop, res, mask);
    cv::imshow("Original", frame);
    cv::imshow("Result", res);
    cv::waitKey(1);
}