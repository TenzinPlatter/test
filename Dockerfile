ARG ROS_DISTRO=${ROS_DISTRO:-kilted}
FROM ghcr.io/greenroom-robotics/ros_builder:${ROS_DISTRO}-latest

ARG ROS_DISTRO
ARG PACKAGE_NAME=pub

# Install deps declared in package.xml (resolves maritime_joystick_msgs etc. via Greenroom apt repos)
WORKDIR /home/package_manifests
COPY package.xml .
RUN platform pkg setup
RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    platform pkg install-deps --package=${PACKAGE_NAME}

WORKDIR /home/ros/${PACKAGE_NAME}
COPY ./ ./
RUN sudo chown -R ros:ros .
RUN source ${ROS_OVERLAY}/setup.sh && platform ros build --package=${PACKAGE_NAME}

ENV CONTROL_UNIT_ID=control_unit_0
ENV DEVICE_ID=device_0

CMD ["/bin/bash", "-c", \
  "source ${ROS_OVERLAY}/setup.sh && \
   ros2 run pub talker \
     --ros-args \
     -p control_unit_id:=$CONTROL_UNIT_ID \
     -p device_id:=$DEVICE_ID"]
