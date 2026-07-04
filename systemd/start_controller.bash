#!/bin/bash

source /opt/ros/foxy/setup.bash
source /usr/local/bin/carm_ws_ros2/install/setup.bash
export LD_LIBRARY_PATH=/opt/etherlab/lib:/usr/local/lib:$LD_LIBRARY_PATH
cd /usr/local/bin/carm_ws_ros2

cpu_cores=`grep -c ^processor /proc/cpuinfo`
if [ "$cpu_cores" -eq 2 ]; then
    taskset -c 1 ros2 run arm_control arm_control_exe
else
    ros2 run arm_control arm_control_exe
fi
