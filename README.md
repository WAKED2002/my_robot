# my_robot

A small drivable robot simulated in Gazebo and controlled with ROS 2 Jazzy.
It maps a room, localizes itself, and patrols several goals with Nav2.
A camera on the robot is used to read images and find colors.

## What it does

- Simulates the robot and a room in Gazebo (`urdf/robot.urdf`, `worlds/room.sdf`)
- Builds a map with SLAM Toolbox and navigates with Nav2 (`config/`, `maps/`)
- Patrols a list of goals with a shell script (`scripts/patrol.sh`)
- C++ nodes in `src/`: pose reader, go-to-goal, circle driver, battery monitor, camera reader, color finder, heading reader, heading PID controller

## Requirements

- Ubuntu 24.04 (tested in WSL2)
- ROS 2 Jazzy
- Gazebo Harmonic with `ros_gz_bridge`
- Nav2 and SLAM Toolbox

## Build

    cd ~/ros2_ws
    colcon build --packages-select my_robot
    source install/setup.bash

## Run

    ros2 launch my_robot sim_nav.launch.py

In a second terminal, start the patrol:

    bash src/my_robot/scripts/patrol.sh

## Heading controller

`heading_pid` turns the robot to a target heading with a P controller. The gain and the target are ROS parameters:

    ros2 run my_robot heading_pid --ros-args -p kp:=3.0 -p target_deg:=90.0

I tested Kp = 1, 3 and 8. Notes: [docs/control_note.md](docs/control_note.md)

![Kp comparison](docs/kp_plot.png)

## Status

Work in progress. I am learning robotics step by step. Done: P control for heading. Next: add I and D to the node, and a demo GIF of the patrol.
