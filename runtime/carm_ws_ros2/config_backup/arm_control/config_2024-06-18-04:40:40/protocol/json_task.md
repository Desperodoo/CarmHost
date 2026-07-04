## 连续任务脚本指令
### 1.cmd_mc_movej
轴点位运动

```cpp
{
   "data" : {
      "abs" : true,
      "axis_list" : [ 0, 2 ],
      "smooth_level" : 0,
      "speed" : 20,
      "target_pos" : [ 0.20000000000000001, 0.29999999999999999 ]
   },
   "id" : "cmd_mc_movej",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "uid" : "M(ML.m4prZze/e/6%vyv",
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
### 2.cmd_mc_movel

```cpp
{
   "data" : {
      "abs" : true,
      "axis_list" : [ 0, 1, 3 ],
      "smooth_level" : 100,		//平滑等级百分比，0-100，100时在路径的55%长度点开始平滑过渡，需要后面跟着直线/圆弧指令才生效
      "speed" : 20,
      "target_pos" : [ 0.10000000000000001, 0.20000000000000001, 0.29999999999999999 ]
   },
   "id" : "cmd_mc_movel",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "uid" : "wNObJsFoX}ek1Yc%Pw,*",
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
### 3.cmd_mc_movec

#### 三点圆弧（螺旋线）（两轴三轴圆弧）
```cpp
{
   "data" : {
      "abs" : true,
      "arc_type" : 0,	//圆弧类型，0-三点圆弧
      "axis_list" : [ 0, 1 ],
      "mid_pos" : [ 0.10000000000000001, 0.20000000000000001 ], //中间点
      "speed" : 20,
      "smooth_level" : 100,		//平滑等级百分比，0-100，100时在路径的55%长度点开始平滑过渡，需要后面跟着直线/圆弧指令才生效
      "target_pos" : [ 0, 0.29999999999999999 ]
   },
   "id" : "cmd_mc_movec",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "uid" : "3j94QffOLGH}h^B6LP;?",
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
#### 圆心圆弧(螺旋线)（两轴三轴圆弧）（2025.03.12）
```cpp
{
   "data" : {
      "abs" : true,
      "arc_type" : 1,                                 //圆弧类型，1-圆心圆弧        
      "axis_list" : [ 0, 1, -1, 2 ],
      "center_pos" : [ 0.10000000000000001, 0, 0, 0 ],
      "circle" : 5,
      "dir" : 1,
      "smooth_level" : 0,
      "speed" : 100,
      "target_pos" : [ 2, 0.10000000000000001, 0, 3 ]
   },
   "group_id" : 0,
   "id" : "cmd_mc_movec",
   "uid" : "W,YsMKk={K0df7mkmwyz"
}
```
#### 半径圆弧（螺旋线）（两轴圆弧）（2025.03.12）
```cpp
{
   "data" : {
      "abs" : true,
      "arc_type" : 2,                  //圆弧类型，2-半径圆弧
      "axis_list" : [ 0, 1, -1, 2 ],
      "circle" : 4,
      "dir" : 1,
      "radius" : 2,
      "smooth_level" : 0,              
      "speed" : 100,
      "target_pos" : [ 2, 0, 0, 2 ]
   },
   "group_id" : 0,
   "id" : "cmd_mc_movec",
   "uid" : "v.[lE=r`dYx1OgUrIFJ-"
}
```
### 4.cmd_mc_movet
微小线段拟合平滑插补运动
格式一

```cpp
{
   "data" : {
      "axis_list" : [ 0, 1 ],
      "key" : "tar_pos",		//路径名，文件格式为csv文件，需要使用setDataStorge加载文件至控制器
      "speed" : 20,
      "trans_speed" : 20		//过渡路径速度，若连续点路径起始点与轴当前位置不一致，则在平滑插补运动之前，插入轴点位运动至路径起始点
   },
   "id" : "cmd_mc_movet",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "uid" : "xi(356-cC_-IUivlUeLx",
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
格式二

```cpp
{
   "data" : {
      "axis_list" : [ 0, 1 ],
      "speed" : 20,
      "trans_speed" : 20,
      "target_pos": [	//指定路径点
         [0,0],
         [0.1,0.1],
         [0.2,0.2],
         [0.3,0.3],
         [0.4,0.4],
         [0.5,0.5],
         [0.6,0.6],
         [0.7,0.7],
         [0.8,0.8],
         [0.9,0.9],
         [1,1]
      ]
   },
   "id" : "cmd_mc_movet",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "uid" : "xi(356-cC_-IUivsfserg",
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
### 5.cmd_io_op   (11.03)
设置输出IO

```cpp
{
   "rtu_id": 0,
   "module_id": 0,
   "index": 0,
   "value": 0,
   "group_id" : 0,
   "id" : "cmd_io_op",
   "type" : "DI",                      //字符串类型，DI：debug模式下设置输入IO，DO：设置输出IO，不指定时，默认为设置DO
   "uid" : ":|e)w~[MGBi|WD%M{d]C"
}
```
### 6.cmd_mc_cond_io_op (2025.03.05)
设置条件IO

```cpp
{
   "id" : "cmd_mc_cond_io_op",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "trigger_times": 1                      //条件达成后，输出IO设置或事件操作次数达到该设置值则不再触发，条件不成立时，输出IO设置或事件操作次数清零，不设置时默认只要条件达成，则一直触发
    "release_flag": false,                  //条件达成且输出IO设置或事件操作次数大于或等于设置的trigger_times值时，清除该条件，不设置时，默认不自动清除条件
   "input" : [                      //条件，支持多个输入IO
      {
         "rtu_id": 0,
         "module_id": 0,
         "index": 0,
         "trigger_mode": 0         //不设置时，默认为0，触发模式：0-上升沿，1-下降沿，2-高电平，3-低电平    
      },
      {
         "rtu_id": 0,
         "module_id": 0,
         "index": 1,
         "trigger_mode": 0         //不设置时，默认为0，触发模式：0-上升沿，1-下降沿，2-高电平，3-低电平    
      }
   ],
   "output" : [               //条件满足时执行输出IO，支持多个输出IO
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
   "uid" : "PT!wMKjKPA(dD/tZc_S:"
}
```
### 7.cmd_wait_op (11.03)
等待指令，可设置等待条件及输出IO
```cpp
{
   "id" : "cmd_wait_op",
   "group_id": 0,                  //任务组号，范围与控制器配置的子任务执行器数量一致
   "input" : [                   //等待条件，支持多个输入IO
      {
         "rtu_id": 0,
         "module_id": 0,
         "index": 0,
         "value": 1
      },
      {
         "rtu_id": 0,
         "module_id": 0,
         "index": 1,
         "value": 1
      }
   ]
   "operation" : {		//等待条件成功时执行输出IO，支持多个输出IO
      "output" : [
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
      ]
   },
   "permanent" : true,		//true-永久等待，false-按等待时间等待
   "timeout_operation" : {	//等待超时时设置输出IO，支持多个输出IO
      "output" : [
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
      ]
      "stop" : true		//等待超时时停止任务
   },
   "uid" : "l=aKB*3YPa+*wZGr_x^5",
   "wait_time" : -1			//等待超时时间，单位毫秒，permanent为false时生效
}
```
## 9.29新增
## 10.10新增
### cmd_set_motor_mode
设置电机模式
```cpp
{
   "group_id" : 0,                  //任务组
   "id" : "cmd_set_motor_mode",     //
   "mode" : 4,                      //电机模式：1-位置模式，3-回零模式，4-速度模式
   "motor_list" : [ 0, 1 ],         //电机序号列表
   "uid" : "Oq56kd*KGS]V`qpBbNCR"
}
```
### cmd_set_motor_speed
设置电机模式

格式一

motor_list为空，speed仅有一个，该格式表示设置所有配置轴速度为speed
```cpp
{
   "group_id" : 0,
   "id" : "cmd_set_motor_speed",
   "motor_list" : [],               //轴列表为空
   "speed" : [ 0 ],                 //速度列表个数为1
   "uid" : "fH4Wx7_j:*t8f3=`e1A"
}
```
格式二

配置指定轴速度，轴数量需与速度数量一致
```cpp
{
   "group_id" : 0,
   "id" : "cmd_set_motor_speed",
   "motor_list" : [0,3,4],          //轴列表
   "speed" : [ 0,0,0 ],             //速度列表
   "uid" : "fH4Wx7_j:*t8f3=`e1A"
}
```

### cmd_set_ctrl_value （2025.1.2）
设置STATUS、CTRL值，STATUS仅在控制器为debug模式时才可设置
```cpp
{
   "group_id" : 0,
   "id" : "cmd_set_ctrl_value",
   "index" : 0,
   "module_id" : 0,
   "rtu_id" : 0,
   "type" : "CTRL",  //"CTRL", "STATUS"-debug有效
   "uid" : "SOP}O-b`u=;V+TA}aA(*",
   "value" : "1"     //转换成无符号数字符串
}
```
### cmd_set_da_value （2025.2.17）
设置STATUS、CTRL值，STATUS仅在控制器为debug模式时才可设置
```cpp
{
   "group_id" : 0,
   "id" : "cmd_set_da_value",
   "index" : 0,
   "module_id" : 0,
   "rtu_id" : 0,
   "type" : "DA",  //"DA", "AD"-debug有效
   "uid" : "SOP}O-b`u=;V+TA}aA(*",
   "value" : "1"     //转换成无符号数字符串
}
```
