WS=/usr/local/bin/carm_ws_ros2
carm_log(){ 
	cd $WS/carm_log/$1 
	if [ $# == 1 ]; then 
		echo "cat log"
		cat info_log
	elif [ $# == 2 ]; then
		if [ $2 == '-t' ]; then
			echo "tail log"
			tail -f -n +0 info_log
		fi
	fi 
}

carm_run(){ 
	cd $WS/
	source /opt/ros/foxy/setup.bash
	source install/setup.bash
	echo "run package $1"
	local temp=$1
	if [ $temp == "carm_controller" ]; then
		temp="carm_controller carm_controller_exe"
	elif [ $temp == "carm_controller_multi" ]; then
		temp="carm_controller_multi carm_controller_exe"
	elif [ $temp == "gluing_transit_server" ]; then
		temp="gluing_process_sdk gluing_transit_server"
	elif [ $temp == "motor_control" ]; then
		temp="motor_control motor_control"
	elif [ $temp == "arm_control" ]; then
		temp="arm_control arm_control"
	elif [ $temp == "motion_ros2" ]; then
		temp="motion_ros2 motion_ros_exe"
	elif [ $temp == "carm_deployer" ]; then
		temp="carm_deployer carm_deployer"
	elif [ $temp == "cmotion" ]; then
		temp="cmotion cmotion_keyboard"
	elif [ $temp == "carm_task_flow_bt" ]; then
		temp="carm_task_flow_bt task_flow_bt"
	elif [ $temp == "match_online" ]; then
		ros2 launch match_online start.launch
		return 0
	elif [ $temp == "groot" ]; then
		ros2 run groot Groot
		return 0
	elif [ $temp == "avoider" ]; then
		ros2 run avoider occupy_node
		return 0
	elif [ $temp == "object_tracking" ]; then
		ros2 launch spencer_people_tracking_launch tracking_on_robot.py
		return 0
	fi
	ros2 run $temp
}

carm_debug(){ 
	cd $WS/
	source /opt/ros/foxy/setup.bash
	source install/setup.bash
	local temp=$1
	if [ $temp == "carm_controller" ]; then
		temp="carm_controller carm_controller_exe"
	elif [ $temp == "carm_controller_multi" ]; then
		temp="carm_controller_multi carm_controller_exe"
	elif [ $temp == "gluing_transit_server" ]; then
		temp="gluing_process_sdk gluing_transit_server"
	elif [ $temp == "motor_control" ]; then
		temp="motor_control motor_control"
	elif [ $temp == "arm_control" ]; then
		temp="arm_control arm_control"
	elif [ $temp == "carm_task_flow_bt" ]; then
		temp="carm_task_flow_bt task_flow_bt"
	elif [ $temp == "motion_ros2" ]; then
		temp="motion_ros2 motion_ros_exe"
	elif [ $temp == "carm_deployer" ]; then
		temp="carm_deployer carm_deployer"
	elif [ $temp == "match_online" ]; then
		temp="match_online perception_node"
	elif [ $temp == "groot" ]; then
		temp="groot Groot"
	elif [ $temp == "cmotion" ]; then
		temp="cmotion cmotion_keyboard"
	elif [ $temp == "avoider" ]; then
		temp="avoider occupy_node"
	fi
	ros2 run --prefix 'gdb -ex run' $temp
}

carm_build(){ 
	cd $WS/ 
	source /opt/ros/foxy/setup.bash
	source install/setup.bash
	# echo "build package $1" 
	# colcon build --packages-up-to $1
	local input
	for i in "$*"
	do
	input="$input $i"
	done
	echo "build package $input"
	colcon build --packages-up-to $input
}
carm_single_build(){ 
	cd $WS/ 
	source /opt/ros/foxy/setup.bash
	source install/setup.bash
	# echo "build package $1" 
	# colcon build --packages-up-to $1
	local input
	for i in "$*"
	do
	input="$input $i"
	done
	echo "build package $input"
	colcon build --packages-select $input
}

carm_sshfs(){
	local valnum=$#
	local user_name="nvidia"
	local port="4501"
	local ip="172.17.93.218"
	local mount_point="remote_nvidia/"
	local last_val="none"
	local remote_folder="/home/nvidia/carm_ws_ros2/"
	if [ $# -lt 2 ]; then
		echo "至少需要两个参数, 1-机器编号(1,2,3...), 2-本地挂载点"
	fi
	local robot_id=$1
	mount_point=$2
	# echo "item num $#"
	# for ((i=1; i<=valnum; i++))  
    # do
	# 	echo "item ${!i} "
	# 	if [ $i == $# ]; then
	# 		echo "mount point ${!i}"
	# 		mount_point=${!i}
	# 		break;
	# 	fi
	#     if [ ${!i} == "-u" ]; then
	# 		last_val="-u"
	# 		continue
	# 	elif [ ${!i} == "-p" ]; then
	# 		last_val="-p"
	# 		continue
	# 	elif [ ${!i} == "-i" ]; then
	# 		last_val="-i"
	# 		continue
	# 	elif [ ${!i} == "-r" ]; then
	# 		last_val="-r"
	# 		continue
	#     fi
	# 	echo "last item $last_val"
	# 	if [ $last_val == "-u" ]; then
	# 		user_name=${!i}
	# 	elif [ $last_val == "-p" ]; then
	# 		port=${!i}
	# 	elif [ $last_val == "-i" ]; then
	# 		ip=${!i}
	# 	elif [ $last_val == "-r" ]; then
	# 		remote_folder=${!i}
	# 	fi
    # done
	# echo "$port$robot_id $user_name@$ip:$remote_folder $mount_point"
	sshfs -p $port$robot_id $user_name@$ip:$remote_folder $mount_point
}	

carm_update(){
	if [ $# -lt 1 ]; then
		echo "至少需要一个参数, 如: carm_update carm_controller"
		return 1
	fi
	package=$1
	if [ ! -d $WS/src/$package ]; then
		echo "package $package not exist."
		return 1
	fi
	cd $WS/src/$package
	shift
	echo "update $package to remote device."
	local input
	for i in "$*"
	do
	input="$input $i"
	done
	echo "params: $input"
	./dpkg.sh $input
}
