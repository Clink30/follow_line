#include "LineFollower/LineFollower.h"

int main(int argc, char** argv)
{
    ros::init(argc, argv, "line_follower");
    ros::NodeHandle nh;
    
    LineFollower lf(nh);

    ros::spin();
    return 0;
}