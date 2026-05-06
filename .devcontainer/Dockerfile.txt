FROM mcr.microsoft.com/devcontainers/cpp:2-debian13

ARG REINSTALL_CMAKE_VERSION_FROM_SOURCE="none"

# Install dependencies for noVNC + websockify
RUN apt-get update && \
    apt-get install -y \
        git \
        python3 \
        python3-pip \
        net-tools \
        x11vnc \
        xvfb \
        fluxbox \
        wget \
        supervisor && \
    rm -rf /var/lib/apt/lists/*

# Clone noVNC + websockify
RUN git clone https://github.com/novnc/noVNC.git /opt/novnc && \
    git clone https://github.com/novnc/websockify.git /opt/novnc/utils/websockify && \
    ln -s /opt/novnc/vnc.html /opt/novnc/index.html

# Expose noVNC default port
EXPOSE 6080

# Add supervisor config to launch Xvfb, x11vnc, and noVNC proxy
RUN mkdir -p /etc/supervisor/conf.d
RUN mkdir -p /var/supervisor

RUN chown -R vscode /var/supervisor

COPY supervisord-novnc.conf /etc/supervisor/conf.d/supervisord-novnc.conf

RUN echo "export DISPLAY=:0" >> /home/vscode/.bashrc
RUN echo "export CLASSPATH=/var/libs/stdlib.jar:." >> /home/vscode/.bashrc

# Optionally install the cmake for vcpkg
COPY ./reinstall-cmake.sh /tmp/

RUN if [ "${REINSTALL_CMAKE_VERSION_FROM_SOURCE}" != "none" ]; then \
        chmod +x /tmp/reinstall-cmake.sh && /tmp/reinstall-cmake.sh ${REINSTALL_CMAKE_VERSION_FROM_SOURCE}; \
    fi \
    && rm -f /tmp/reinstall-cmake.sh

# [Optional] Uncomment this section to install additional vcpkg ports.
# RUN su vscode -c "${VCPKG_ROOT}/vcpkg install <your-port-name-here>"

# [Optional] Uncomment this section to install additional packages.
# RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
#     && apt-get -y install --no-install-recommends <your-package-list-here>
