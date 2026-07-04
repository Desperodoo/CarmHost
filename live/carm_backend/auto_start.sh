#! /usr/bin/bash

PYTHON_VERSION=$(python3 --version | awk '{print $2}')
PYTHON_MAJOR_MINOR=$(echo $PYTHON_VERSION | cut -d. -f1,2)

# 设置 Python 依赖路径
export PYTHONPATH="$HOME/.local/lib/python${PYTHON_MAJOR_MINOR}/site-packages/":"/var/www/backend/carm_backend/dependencies/"

# 执行 setup.bash 以配置 carm 模块环境（必需，用于导入 carm 模块）
# 注意：必须 source setup.bash 才能正确导入 carm 模块
echo "[auto_start.sh] Starting backend service..."
echo "[auto_start.sh] Looking for setup.bash..."

SDK_DIRS=(
    "/usr/local/bin/carm_ws_ros2/arm_control_sdk"
    "/usr/local/bin/arm_control_sdk"
)

SETUP_EXECUTED=false
for SDK_DIR in "${SDK_DIRS[@]}"; do
    echo "[auto_start.sh] Checking SDK directory: $SDK_DIR"
    if [ -d "$SDK_DIR" ]; then
        SETUP_SCRIPT="$SDK_DIR/setup.bash"
        echo "[auto_start.sh] Checking for setup.bash: $SETUP_SCRIPT"
        if [ -f "$SETUP_SCRIPT" ]; then
            echo "[auto_start.sh] Found setup.bash, sourcing it..."
            # source setup.bash 会设置 LD_LIBRARY_PATH 和 arm_control_sdk_DIR
            # 这对于导入 carm 模块是必需的
            source "$SETUP_SCRIPT"
            SETUP_EXECUTED=true
            echo "[auto_start.sh] Setup.bash executed successfully:"
            echo "  - arm_control_sdk_DIR: ${arm_control_sdk_DIR:-not set}"
            echo "  - LD_LIBRARY_PATH: ${LD_LIBRARY_PATH:-not set}"
            break
        else
            echo "[auto_start.sh] Warning: setup.bash not found at $SETUP_SCRIPT"
        fi
    else
        echo "[auto_start.sh] Warning: SDK directory not found: $SDK_DIR"
    fi
done

if [ "$SETUP_EXECUTED" = false ]; then
    echo "[auto_start.sh] ERROR: setup.bash was not executed!"
    echo "[auto_start.sh] This may cause carm module import to fail"
    echo "[auto_start.sh] Please check if setup.bash exists in one of: ${SDK_DIRS[*]}"
fi

cd /var/www/backend/carm_backend
python3 server/app.py --project ARM
