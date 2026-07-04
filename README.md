# CarmHost

Snapshot of the lower-machine CARM host at `10.42.0.101`, collected from the
running robot controller host.

## Contents

- `live/carm_backend/`: live backend used by `carm_backend.service`.
- `live/blockly/`, `live/params/`, `live/changelog/`: live backend-adjacent
  web/config/deployment assets from `/var/www/backend`.
- `backups/backend_backup_20260312/carm_backend/`: backend backup found under
  `/home/cvte`.
- `backups/teleop_backups/`: teleop-related backup files, including joystick
  API/basic implementations.
- `home/carm_bash_scripts/`: shell helpers from the lower-machine user home.
- `systemd/`: service units and controller startup script:
  `arm_control.service`, `carm_backend.service`, `start_controller.bash`.
- `runtime/carm_ws_ros2/install/`: installed ROS2 arm/motor-control runtime,
  including configs, headers, runtime libraries, executables, and robot
  resources.
- `runtime/carm_ws_ros2/arm_control_sdk/`: CARM SDK runtime and Python binding
  sources from the lower machine.
- `runtime/carm_ws_ros2/config_backup/`: arm-control config backups.

## Excluded From Snapshot

The snapshot intentionally excludes generated or bulky non-source artifacts:

- `__pycache__`, `*.pyc`, editor swap files
- build/log/cache directories
- uploaded `.deb` packages and backup packages
- offline Python wheels and source zips
- runtime logs

## Collection Notes

Observed running processes on the host:

- `carm_backend.service` starts `/var/www/backend/carm_backend/auto_start.sh`,
  which runs `python3 server/app.py --project ARM`.
- `arm_control.service` starts `/usr/local/bin/start_controller.bash`, which
  runs the ROS2 `arm_control` executable.

This repository is a host snapshot, not a clean upstream source tree. Some
controller components are present only as installed headers, libraries,
executables, configs, and resources because the lower machine did not expose a
full source workspace for those components.

