
FROM mcr.microsoft.com/devcontainers/cpp:noble
FROM murilomarinho/coppeliasim:latest
RUN echo "alias coppeliasim='~/utils/CoppeliaSim_Edu_${COPPELIASIM_RELEASE}_${UBUNTU_VERSION}/coppeliaSim.sh &' ">> ~/.bashrc

ARG REINSTALL_CMAKE_VERSION_FROM_SOURCE="none"

# Optionally install the cmake for vcpkg
COPY ./reinstall-cmake.sh /tmp/

RUN if [ "${REINSTALL_CMAKE_VERSION_FROM_SOURCE}" != "none" ]; then \
        chmod +x /tmp/reinstall-cmake.sh && /tmp/reinstall-cmake.sh ${REINSTALL_CMAKE_VERSION_FROM_SOURCE}; \
    fi \
    && rm -f /tmp/reinstall-cmake.sh

# [Optional] Uncomment this section to install additional vcpkg ports.
# RUN su vscode -c "${VCPKG_ROOT}/vcpkg install <your-port-name-here>"

### zmq interface
RUN apt-get update -q \
    && apt-get upgrade -y \
    && apt install libzmq3-dev libboost-all-dev \
    && apt-get autoremove -y \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

## franka panda dynamic model
RUN git clone https://github.com/ElliotWinterbottom/FrankaEmikaPandaDynModel.git && \
 cd FrankaEmikaPandaDynModel/franka_panda_model/ && \
 ls && \
 mkdir build && \
 cd build && \
 cmake .. && \
 cmake --build . && \
 cmake --install .  && \
 cd ../.. && \
 echo install complete
