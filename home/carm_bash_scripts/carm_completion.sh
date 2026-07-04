
carm_project="carm_controller carm_task_flow carm_msgs carm_ros2 carm_deployer cmotion motion_ros2 avoider
            chassis_interfaces match_online coverage_plan groot carm_sdk2 mlog moma_msgs moma_data_manager
            carm_utilities carm_task_flow_bt carm_communication task_flow_api carm_controller_sdk livox_ros_driver2 behaviortree_cpp_v3
            gluing_process_sdk motor_control arm_control carm_process_sdk/gluing_process_sdk carm_controller_multi"
_carm_build() {
    local pre cur opts
 
    COMPREPLY=()
    pre=${COMP_WORDS[COMP_CWORD-1]}
    cur=${COMP_WORDS[COMP_CWORD]}
    opts=$carm_project #补全选项
    COMPREPLY=( $( compgen -W "$opts" -- $cur ) )
}
complete  -F _carm_build  carm_build
complete  -F _carm_build  carm_single_build
complete  -F _carm_build  carm_update

_carm_log() {
    local pre cur opts
 
    COMPREPLY=()
    pre=${COMP_WORDS[COMP_CWORD-1]}
    cur=${COMP_WORDS[COMP_CWORD]}
    opts=$carm_project
    COMPREPLY=( $( compgen -W "$opts" -- $cur ) )
    
    for ((i=0; i<=2; i++))  
    do
	    if [ "${COMP_WORDS[1]}" == "${COMPREPLY[i]}" ]; then
		  COMPREPLY=( $(compgen -W "-t" -- $cur) )
		  return 0
	    fi
    done   
}
complete  -F _carm_log  carm_log

_carm_run() {
    local pre cur opts
 
    COMPREPLY=()
    pre=${COMP_WORDS[COMP_CWORD-1]}
    cur=${COMP_WORDS[COMP_CWORD]}
    opts="carm_controller gluing_transit_server motion_ros2 carm_deployer match_online groot cmotion carm_task_flow_bt avoider motor_control arm_control carm_controller_multi"
    COMPREPLY=( $( compgen -W "$opts" -- $cur ) ) 
}
complete  -F _carm_run  carm_run
complete  -F _carm_run  carm_debug


