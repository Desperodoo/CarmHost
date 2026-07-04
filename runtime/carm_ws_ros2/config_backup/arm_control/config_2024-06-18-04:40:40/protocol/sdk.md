## sdk协议
#### 1.运动控制
#### 1.1 motionControl (2025.03.04)
##### 指定轴点位运动
```cpp
 {
     "command": "motionControl",
     "motion_type": 0,                 //0-move_axis
     "axis_list": [0, 1, 3],         //int数组，轴号列表
     "target_pos": [0.1, 0.2, 0.1],  //double数组，单位米/弧度，运动目标位置或相对位置
     "abs": true,                    //bool，true-绝对位置，false-相对位置
     "speed": 20,                     //速度百分比
     "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
     "task_level": "Task_Parallel",  //任务优先级：Task_General-普通优先级，执行需等前面指令执行完毕，Task_Parallel-在该任务组下并行，并行运动不可出现重复轴。可选参数，不设置时默认为Task_General
     "task_key": "20240826181502219839",
     "external_io" : [
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 1,
            "value" : 0
        },
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 0,
            "value" : 1
        }
    ]
 }
```
##### 指定轴直线运动

```cpp
{
    "command": "motionControl",
    "motion_type": 1,                     //1-move_line
    "axis_list": [0, 1, 3, 4],          //int数组，轴号列表, 至少2个轴，大于3轴时，后续轴为附加轴
    "target_pos": [0.1, 0.2, 0.1, 0.1], //double数组，单位米/弧度，运动目标位置或相对位置
    "abs": true,                        //bool，true-绝对位置，false-相对位置
    "speed": 20,                         //速度百分比
    "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
    "task_level": "Task_Parallel",  //任务优先级：Task_General-普通优先级，执行需等前面指令执行完毕，Task_Parallel-在该任务组下并行，并行运动不可出现重复轴。可选参数，不设置时默认为Task_General
    "task_key": "20240826181502219839",
    "external_io" : [
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 1,
            "value" : 0
        },
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 0,
            "value" : 1
        }
    ]
}
```
##### 指定轴圆弧运动

###### 三点圆弧（螺旋线）（两轴三轴圆弧）
```cpp
{
    "command": "motionControl",
    "motion_type": 2,                         //2-move_arc
    "arc_type": 0,                          //int, 0-三点圆弧，1-圆心圆弧，2-半径圆弧
    "axis_list": [0, 1, 3, 4],              //int数组，轴号列表, 至少2个轴，大于3轴时，后续轴为附加轴
    "mid_pos": [0.1, 0.2, 0.1, 0.1],        //double数组，单位米/弧度，中间点位置
    "target_pos": [0.1, 0.2, 0.1, 0.1],     //double数组，单位米/弧度，运动目标位置
    "abs": true,                            //bool，true-绝对位置，false-相对位置
    "speed": 20,                             //速度百分比
    "circle": 0,                             //int, <=0-圆弧，>0-单圈/多圈圆
    "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
    "task_level": "Task_Parallel",  //任务优先级：Task_General-普通优先级，执行需等前面指令执行完毕，Task_Parallel-在该任务组下并行，并行运动不可出现重复轴。可选参数，不设置时默认为Task_General
    "task_key": "20240826181502219839",
    "external_io" : [
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 1,
            "value" : 0
        },
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 0,
            "value" : 1
        }
    ]
}
```
##### 圆心圆弧（螺旋线）（两轴三轴圆弧）（2025.03.12）
```cpp
{
    "command" : "motionControl",
    "motion_type" : 2,
    "abs" : true,                                       //true: 点位为绝对值，false: 点位为相对值
    "arc_type" : 1,                                     //int, 0-三点圆弧，1-圆心圆弧，2-半径圆弧
    "axis_list" : [ 0, 1, -1, 2 ],                      //int数组，轴号列表, 至少2个轴，前4个轴可指定为虚轴
    "center_pos" : [ 0.10000000000000001, 0, 0, 0 ],    //圆心
    "target_pos" : [ 2, 0.10000000000000001, 0, 3 ],    //目标点
    "circle" : 5,                                       //圆弧圈数
    "dir" : 1,                                          //圆弧方向
    "group_id" : 0,                                     //任务组
    "speed" : 100,                                      //速度等级
    "task_key" : "20250312115726767721",
    "task_level" : "Task_Parallel"                      //任务优先级：Task_General-普通优先级，执行需等前面指令执行完毕，Task_Parallel-在该任务组下并行，并行运动不可出现重复轴。可选参数，不设置时默认为Task_General
}
```
> 圆心圆弧参数说明
> - axis_list：轴列表
>   1. 至少指定2个轴作圆弧（螺旋线）运动
>   2. 前三个轴任意一个轴可指定为虚轴，指定为虚轴时，忽略该轴的目标值，规划时忽略该轴进行规划
>   3. 当轴数大于3时，排序大于3的轴跟随前三个轴运动，运动时间与前三个轴一致
>   4. 轴数大于3时，前三个轴指定其中一个轴为虚轴，即剩余2个轴参与平面圆规划，大于3的轴作跟随运动，可将前三个轴中的实轴与其中一个随动轴组成x,y,z正交系联动平台，即可实现圆柱螺旋线运动，圆柱螺旋线平面由前两个实轴决定，高度由随动轴确定
>   5. 若想实现空间任意圆柱螺旋线运动，可指定前三个实轴确定空间圆平面，第四个轴指定为虚轴，该虚轴目标值（target_pos）确定圆柱螺旋线在圆平面法向量方向的高度
> - center_pos: 圆心
>   1. 仅当前三个轴指定为实轴时需要确定实际值，前三个轴指定为虚轴时设置为0即可，大于3的随动轴该值指定为0
>   2. 起始点、圆心、目标点不可为相同点或不可三点共线
> - target_pos: 目标值
>   1. 前三个轴指定为虚轴时，对应的轴值设置为0即可
>   2. 当起始点与圆心的距离小于目标点与圆心的距离时，在圆平面上，轨迹为绽放螺旋线，若指定了螺旋线高度，则轨迹为绽放螺旋柱
>   3. 当起始点与圆心的距离大于目标点与圆心的距离时，在圆平面上，轨迹为收敛螺旋线，若指定了螺旋线高度，则轨迹为收敛螺旋柱
>   4. 当起始点与圆心的距离等于目标点与圆心的距离时，在圆平面上，轨迹为圆弧，若指定了螺旋线高度，则轨迹为圆柱螺旋线
>   5. 起始点、圆心、目标点不可为相同点或不可三点共线
> - dir: 圆弧（螺旋线）方向
>   1. 对于两轴圆弧的情况，dir为1表示从坐标轴正无穷向圆平面正视时的顺时针方向，为-1时表示从坐标轴正无穷向圆平面正视时的逆时针方向
>   2. 对于三轴圆弧（任意空间螺旋柱），dir为1时表示优弧，dir为-1时表示劣弧

##### 半径圆弧（螺旋线）（两轴圆弧）（2025.03.12）
```cpp
{
    "command" : "motionControl",
    "motion_type" : 2,
    "arc_type" : 2,                     //int, 0-三点圆弧，1-圆心圆弧，2-半径圆弧
    "abs" : true,                       //true: 点位为绝对值，false: 点位为相对值
    "axis_list" : [ 0, 1, -1, 2 ],      //int数组，轴号列表, 至少2个轴
    "circle" : 4,                       //圆弧圈数
    "dir" : 1,                          //圆弧方向，1-顺时针，2-逆时针
    "group_id" : 0,                     
    "radius" : 2,                       //圆弧半径，大于0为优弧，小于0为劣弧
    "speed" : 100,
    "target_pos" : [ 2, 0, 0, 2 ],      //目标位置
    "task_key" : "20250312144300240904",
    "task_level" : "Task_Parallel",
    "uid" : "v.[lE=r`dYx1OgUrIFJ-"
}
```
> 半径圆弧参数说明
> - axis_list: 轴列表
>   1. 半径圆弧为两轴圆弧，因此轴列表指定轴大于等于3时，前三个轴需指定其中一个轴为虚轴，或其中一个轴的起始值和目标值一致（降维为2维），否则运行时报错
>   2. 轴数大于3时（包含虚轴），大于3的轴作随动运动，运动时间与前三个轴一致，可将前三个轴中的实轴与其中一个随动轴组成x,y,z正交系联动平台，即可实现圆柱螺旋线运动，圆柱螺旋线平面由前两个实轴决定，高度由随动轴确定
> - radius: 半径
>   1. 半径正负值与圆弧方向确定唯一圆心
>   2. 半径长度必须大于目标点与起始点距离的一半，否则报错
> - target_pos：目标点
>   1. 起始点和目标点不可为相同点
##### 小线段路径运动

```cpp
{
    "command": "motionControl",
    "motion_type": 3,                         //3-move_traj
    "axis_list": [0, 1, 3, 4],              //int数组，轴号列表
    "target_points":[                       //路径点位不少于2，绝对值点位
        [0,0,0,0],
        [0.1,0.2,0.3,0.4],
        [0.2,0.3,0.5,0.5]
    ],
    "speed": 20,                             //路径运动速度百分比
    "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
    "task_level": "Task_Parallel",  //任务优先级：Task_General-普通优先级，执行需等前面指令执行完毕，Task_Parallel-在该任务组下并行，并行运动不可出现重复轴。可选参数，不设置时默认为Task_General
    "task_key": "20240826181502219839",
    "external_io" : [
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 1,
            "value" : 0
        },
        {
            "index" : 1,
            "module_id" : 0,
            "rtu_id" : 0,
            "time" : 0.20000000000000001,
            "type" : 0,
            "value" : 1
        }
    ]
}
```
#### 1.2 conditionIO    (2025.03.05)
条件IO

```cpp
{
    "command": "conditionIO",               //设置IO条件
    "task_key": "20240826181502219839",
    "mode": 0,                              //指令执行模式，0-以任务启动，可在连续插补中使用，1-单点立即执行
    "trigger_times": 1                      //条件达成后，输出IO设置或事件操作次数达到该设置值则不再触发，条件不成立时，输出IO设置或事件操作次数清零，不设置时默认只要条件达成，则一直触发
    "release_flag": false,                  //条件达成且输出IO设置或事件操作次数大于或等于设置的trigger_times值时，清除该条件，不设置时，默认不自动清除条件
    "input": [                          //输入IO信号，作为条件, 支持多个输入IO条件
        {                              
            "rtu_id": 0,
            "module_id": 0,
            "index": 0,
            //"value": 1,                 //弃用
            "trigger_mode": 0         //不设置时，默认为0，触发模式：0-上升沿，1-下降沿，2-高电平，3-低电平        
        },
        {                              
            "rtu_id": 0,
            "module_id": 0,
            "index": 1,
            //"value": 1,                 //弃用
            "trigger_mode": 0         //触发模式：0-上升沿，1-下降沿，2-高电平，3-低电平 
        }
    ],
    "output": [                        //（可选）输出IO信号, 满足输入IO条件后触发， 支持多个输出IO设置
        {                             
            "rtu_id": 0,
            "module_id": 1,
            "index": 0,
            "value": 1
        },
        {                             
            "rtu_id": 0,
            "module_id": 1,
            "index": 1,
            "value": 1
        }
    ],
    "event": [                   //（可选）条件触发后执行事件, 事件协议使用控制器sdk协议
        {
            "command": "axisMoveStop",
            "index": 0,
            "response_level": 100
        },
        {
            "command": "axisMoveStop",
            "index": 1,
            "response_level": 100
        }
    ]
}
```
返回
```cpp
{
  "command": "conditionIO",            
  "operation": "get",
  "unique_id": "2025030515345261111"        //条件uid，可用于清除指定的条件
}
```
> 注意
> 1. 该协议提供了方便的组合模式，理论上可任意指定多个条件IO，多个条件达成输出IO或事件，但使用组合时，应根据合理性进行设计，如多个上升沿IO条件很难同时被程序捕获，容易造成无法触发的情况。
> 2. 对于事件event，理论上可以是任意控制器远程协议，条件IO模块不对事件协议进行解析及过滤，在条件达成时直接下发给控制器远程协议接收接口并执行。
> 3. output设置实际上可以使用设置IO的协议作为一个事件，但在执行上有所区别，output在IO条件达成时，直接操作IO设置接口，而事件需要经过控制器协议接收接口传递并解析后才进行IO设置，即output响应会更快一些，实际相差为微妙级
> 4. 可以使用release_flag和trigger_timers组合决定事件触发后是否自动清除，需要注意的是，边沿条件是瞬时触发，一般下个轮询周期即不满足条件，因此边沿条件若想触发后自动清除，trigger_timers需设置为1且release_flag为true.
> 5. 电平条件触发一般会持续一段时间，若不设置release_flag和trigger_timers，output和event将会高频触发（1ms的轮询周期），大部分事件重复高频触发将会不同程度耗费资源，因此需谨慎选用条件IO的触发模式以及设置合理的触发次数
#### 1.3 clearConditionIO   (2025.03.05)
清除条件IO

```cpp
{
    "command": "clearConditionIO",          //清除所有IO条件
    "id_list":[                             //清除指定的条件
        "2025030515345261111"              
    ]
}
```
#### 1.4 setDataStorage
加载/删除控制器路径缓存

```cpp
{
    "command": "setDataStorage",                //更新控制器数据缓存
    "operation": 0,                             //操作类型，0-加载/删除，1-获取一条路径数据，2-获取所有路径名
    //operation=0时，指定path则加载指定路径数据，并添加至当前数据缓存中，指定clear_flag=true时，加载路径前清空所有数据
    //不指定path则清空所有数据
    "path": "/usr/local/bin/carm_ws_ros2/data", //数据路径
    "clear_flag": true,                         //bool，true-清空数据，false-不清空数据
    //operation=1时，获取指定文件名的路径
    "name": "tar_pos",                          //string，数据文件名
    //operation = 2时，获取缓存中所有路径名，不包含点位
}
```
#### 1.5 runJsonTask
执行json任务脚本

```cpp
{
    "command": "runJsonTask",                 //运行json任务，进行连续插补，IO控制，等待IO等
    "script_type": 1,                       //脚本类型，0-文件路径，1-json脚本，自定义或blockly文件
    "times": 1,                             //循环次数
    "script": {}                            //脚本内容
}
```
#### 1.6 setPauseIO (11.03)
设置任务暂停输出IO

```cpp
{
    "command": "setPauseIO",                //设置暂停后输出IO
    "carm_url": "/task_flow",
    "output":[
        {
            "rtu_id": 0,
            "module_id": 0,
            "index": 0,
            "value": 0,
        },
        {
            "rtu_id": 0,
            "module_id": 0,
            "index": 1,
            "value": 0,
        }
    ]
}
```
#### 1.7 pauseTask
暂停json任务执行

```cpp
{
    "command": "pauseTask",                 //暂停任务
    "carm_url": "/task_flow",
    "response_level": 200                   //int，响应周期，一个周期1ms
}
```
#### 1.8 resumeTask
恢复json任务执行

```cpp
{
    "command": "resumeTask",                //恢复任务  
    "carm_url": "/task_flow",
    "response_level": 200                   //int，响应周期，一个周期1ms
}
```
#### 1.9 setCamParams
设置电子凸轮参数

```cpp
{   
    "command": "setCamParams",          //设置电子凸轮参数
    "carm_url": "/ecam",
    "master_index": 0,  //主轴
    "slave_index": 1,   //随动轴
    "master_absolute": 0,   //主轴绝对位置，0-相对位置，1-绝对位置
    "slave_absolute": 0,    //随动轴绝对位置，0-相对位置，1-绝对位置
    "cam_table": {
        "type": 1,  //电子凸轮
        "table": [      //电子凸轮表，第一列：主轴位置，第二列：随动轴位置，第三列：主轴速度， 第四列：随动轴速度比
            [
                0,
                0,
                0,
                0
            ],
            [
                2.4,
                2,
                1,
                0
            ],
            [
                4.4,
                4,
                1,
                0
            ],
            [
                6.28,
                6.28,
                0,
                0
            ]
        ]
    }
}
```
设置龙门跟随参数

```cpp
{   
    "command": "setCamParams",
    "carm_url": "/ecam",
    "master_index": 0,
    "slave_index": 1,
    "cam_table": {
        "type": 0,  //电子齿轮/龙门跟随
        "sync_error": 0.0001   //同步误差, 单位米/弧度, 随动轴与主轴的位置误差大于该值时报错
    }
}
```
#### 1.10 setCamIn
电子凸轮耦合

```cpp
{
    "command": "setCamIn",                //启动电子凸轮，需先设置电子凸轮参数
    "carm_url": "/ecam",
    "master_index": 0,
    "slave_index": 1
}
```
#### 1.11 setCamOut
电子凸轮解耦

```cpp
{
    "command": "setCamOut",             //关闭电子凸轮
    "carm_url": "/ecam",
    "master_index": 0,
    "slave_index": 1
}
```
## 9.29新增协议
#### 1.12 setAxisKinematicsParams (2025.03.05)
设置轴运动参数

```cpp
{
    "command": "setAxisKinematicsParams",
    "arm_index": 0,
    "velocity": [				//每个数组元素第一位为轴索引号，第二个元素为上限值
        [1, 6.28],
        [2, 3]
    ],
    "acceleration": [			//加速度-减速度，第三位为减速度，不指定时，使用加速度作为减速度
        [1, 30, 20],
        [2, 15, 10]
    ],
    "jerk": [					//加加速度
        [1, 180],
        [2, 90]
    ]
}
```
#### 1.13 getAxisKinematicsParams (2025.03.05)
获取轴运动参数

```cpp
{
    "command": "getAxisKinematicsParams",
    "arm_index": 0
}
```
返回

```cpp
{
  "command": "getAxisKinematicsParams",
  "operation": "get",
  "velocity": [3,3,3,3,3,3,3,3,3,3],				//所有轴的速度
  "acceleration": [15,15,15,15,15,15,15,15,15,15],	//所有轴的加速度
  "deceleration": [15,15,15,15,15,15,15,15,15,15],	//所有轴的减速度
  "jerk": [75,75,75,75,75,75,75,75,75,75]			//所有轴的加加速度
}
```
#### 1.14 setCartesianKinematicsParams (2025.03.05)
设置笛卡尔（直线/圆弧）运动参数

```cpp
{
    "command": "setCartesianKinematicsParams",
    "arm_index": 0,
    "velocity": 2,
    "acceleration": 10,
    "deceleration": 8,      //减速度，不指定时，使用加速度作为减速度
    "jerk": 50
}
```
#### 1.15 getCartesianKinematicsParams (2025.03.05)
获取笛卡尔运动参数

```cpp
{
    "command": "getCartesianKinematicsParams",
    "arm_index": 0
}
```
返回

```cpp
{
  "acceleration": 10,
  "command": "getCartesianKinematicsParams",
  "jerk": 50,
  "operation": "get",
  "velocity": 2,
  "deceleration": 8
}
```
#### 1.16 webRecieveTasks
停止运动（更新）

```cpp
{
    "command": "webRecieveTasks",
    "sig_name": "SIG_STOP",
    "task_id": "TASK_SIGNAL",
    "task_level": "Task_Override",
    "response_level": 100,		//响应周期数
    "task_key": 20240826181502219839
}
```
#### simulateInputIO (11.03)
仿真模式下设置输入IO状态
```cpp
{
    "command": "simulateInputIO",
    "rtu_id"：0，
    "module_id": 1, //卡片id
    "index": 0,
    "value": 1
}
```
#### getAxisesMode  (10.16)
获取当前机器人所有轴模式
```cpp
{
    "command": "getAxisesMode"
}
```
响应
```cpp
{
    "command": "getAxisesMode",
    "operation": "get",
    "mode": [1,1,1,1]
}
```

#### getAxisesServoState (10.16)
获取当前机器人所有轴伺服状态
```cpp
{
    "command": "getAxisesServoState"
}
```
响应
```cpp
{
    "command": "getAxisesServoState",
    "operation": "get",
    "state": [1,1,1,1]
}
```
#### getAxisesServoState (12.31)
获取当前机器人所有轴错误码及错误信息
```cpp
{
    "command": "getAxisesStatus"
}
```
响应
```cpp
{
    "command": "getAxisesStatus",
    "operation": "get",
    "status": [
        {
            "code": 65281,  //电机无错误时为0，错误码与配置文件配置的一致
            "msg": "驱动器过流" //无错误时错误信息为空，错误信息与配置文件定义的一致
        },
        {
            "code": 65282,
            "msg": "驱动器过压"
        },
        {
            "code": 0,
            "msg": ""
        },
        {
            "code": 0,
            "msg": ""
        }
    ]
}
```
#### getAxisesRunState (2025.02.28)
获取当前机器人所有轴运动状态
```cpp
{
    "command": "getAxisesRunState"
}
```
响应
```cpp
{
  "command": "getAxisesRunState",
  "operation": "get",
  "run_state": [0,0,0,1]    //轴运动状态，0-静止状态，1-运动状态
}
```
#### setDigitalOutput (11.03)
设置数字输出，对应sdk set_digital_output_value接口
```cpp
{
    "command": "setDigitalOutput"
    "rtu_id"：0，
    "module_id": 1, //卡片id
    "index": 0,
    "value": 1
}
```

#### getIOBasicInfo (12.17)
获取IO信息，主要用于查询AD/DA, Status/Ctrl位数，该信息与伺服参数配置中RTU驱动的模块类型列表对应
```cpp
{
    "command": "getIOBasicInfo"
}
```
**响应**
```cpp
{
  "command": "getIOBasicInfo",
  "operation": "get",
  "rtu": [
    {
        "ad": [      //AD，这层数组表示RTU中有几块片卡
            [
                "0", "0", "0", "0", "0", "0", "0", "0"
            ],
            [
                //没有时为空数组
            ]
        ],
        "da": [     //DA，这层数组表示RTU中有几块片卡
            [
                //没有时为空数组
            ],
            [
                "0", "0"
            ]
        ],
        "di": [ //DI值，多个口的值合成，具体几个与size对应，最多32个一组，如48个IO口，将被分成32个和6个的组合
            0,0,0,0
        ],
        "do": [ //DO值，多个口的值合成，具体几个与size对应，最多32个一组，如48个IO口，将被分成32个和6个的组合
            0,0,0,0
        ],
        "size": [ //DI-DO-DI-DO..数组个数为2的整倍，DI-DO表示一块片式卡的输入输出口数量，没有时为0
            32,32,32,32
        ],
        "status": [ //status，这层数组表示RTU中有几块片卡
            [
                "0", "0"
            ],
            [
                "0", "0"
            ]
        ],
        "ctrl": [ //ctrl，这层数组表示RTU中有几块片卡
            [ "0" ],
            [ "0" ]
        ],
        "ad_type_size": [   //AD值类型占几个字节（一个字节8位），2即表示16位(bit)
            [ 2,2,2,2,2,2,2,2 ],
            []              //没有时为空数组   
        ],
        "da_type_size": [   //DA值类型占几个字节（一个字节8位），2即表示16位(bit)
            [],         //没有时为空数组
            [ 2, 2 ]
        ],
        "status_type_size": [   //status值类型占几个字节（一个字节8位），4即表示32位(bit)
            [ 4, 4 ],
            [ 4, 4 ]
        ],
        "ctrl_type_size": [ //ctrl值类型占几个字节（一个字节8位），4即表示32位(bit)
            [ 4, 4 ],
            [ 4, 4 ]
        ]
    }
  ]
}
```
#### setDAValue (12.17)
设置数字模拟量输出，考虑到一些平台不支持64位整型精度，因此支持将value设为字符串
```cpp
{
    "command": "setDAValue"
    "rtu_id"：0，
    "module_id": 1, //卡片id
    "index": 0,
    "value": 1234(或"1234")    //无符号数或有符号数，位数使用getIOBasicInfo查询，sdk接口最好对输入数据进行检查，控制器中可响应越界参数
}
```

#### setADValue (12.17)
设置数字模拟量输入，仅在debug模式下支持，考虑到一些平台不支持64位整型精度，因此支持将value设为字符串
```cpp
{
    "command": "setADValue"
    "rtu_id"：0，
    "module_id": 1, //卡片id
    "index": 0,
    "value": 1234(或"1234")    //无符号数或有符号数，位数使用getIOBasicInfo查询，sdk接口最好对输入数据进行检查，控制器中可响应越界参数
}
```

#### setCtrlValue (12.17)
设置控制量输出，考虑到一些平台不支持64位整型精度，因此支持将value设为字符串
```cpp
{
    "command": "setCtrlValue"
    "rtu_id"：0，
    "module_id": 1, //卡片id
    "index": 0,
    "value": 1234(或"1234")    //无符号数或有符号数，位数使用getIOBasicInfo查询，sdk接口最好对输入数据进行检查，控制器中可响应越界参数
}
```

#### setStatusValue (12.17)
设置状态量输入，仅在debug模式下支持，考虑到一些平台不支持64位整型精度，因此支持将value设为字符串
```cpp
{
    "command": "setStatusValue"
    "rtu_id"：0，
    "module_id": 1, //卡片id
    "index": 0,
    "value": 1234(或"1234")    //无符号数或有符号数，位数使用getIOBasicInfo查询，sdk接口最好对输入数据进行检查，控制器中可响应越界参数
}
```
#### axisMoveStop (2025.03.01)
单轴停止运动，仅当轴为速度模式，或为单轴插补时生效，不可在连续插补中停止插补轴
```cpp
{
  "command": "axisMoveStop",        //
  "index": 0,                       //指定轴索引
  "response_level": 101,            //响应周期数，越大停止过程越平缓，耗时越长
  "task_key": "202408261815022198"
}
```

#### setTaskGroup (2025.03.04)
设置任务组规划参数
```cpp
{
  "command": "setTaskGroup",        //
  "index": 0,                       //指定任务组索引
  "lookahead_num": 10            //设置前瞻段数
}
```

## 回调函数
#### 轴运动状态变化回调  (2025.02.28)
轴运动状态变化时，进行回调
```cpp
int register_motor_run_state_changed_callback(std::function<void (int, int)> callback);
int release_motor_run_state_changed_callback();
```