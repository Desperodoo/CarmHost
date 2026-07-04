
### 单指令下发至控制器，完成时返回的数据

```cpp
{
    "command": "webSendRobotState",
    "task": {
        "task_key": "20240929101435129411",
        "group_id": 0
    }
}
```
### 连续任务下发至控制器，每条指令完成时返回的数据

```cpp
{
    "command": "continousTaskResponse",
    "task_key": "20240929101435129411",       //该字符串为任务下发时指令的uid
    "group_id": 0
}
```

> 以上协议在`carm_sdk`中进行解析，并将解析的task_key和group_id经过`task_exe_status_changed_callbacks_`进行回调
