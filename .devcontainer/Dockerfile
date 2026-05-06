FROM mcr.microsoft.com/devcontainers/cpp:2-debian13

ARG REINSTALL_CMAKE_VERSION_FROM_SOURCE="none"

# ── Core utilities + noVNC stack ─────────────────────────────────────────────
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

# ── OpenGL / X11 development headers & Mesa drivers ─────────────────────────
RUN apt-get update && \
    apt-get install -y \
        libgl1-mesa-dev \
        libglu1-mesa-dev \
        mesa-utils \
        libx11-dev \
        libxrandr-dev \
        libxinerama-dev \
        libxcursor-dev \
        libxi-dev \
        libxext-dev && \
    rm -rf /var/lib/apt/lists/*

# ── Build & install GLFW from source ────────────────────────────────────────
RUN git clone --depth 1 --branch 3.4 https://github.com/glfw/glfw.git /tmp/glfw && \
    cmake -S /tmp/glfw -B /tmp/glfw/build \
        -DGLFW_BUILD_DOCS=OFF \
        -DGLFW_BUILD_TESTS=OFF \
        -DGLFW_BUILD_EXAMPLES=OFF \
        -DGLFW_BUILD_WAYLAND=OFF \
        -DGLFW_BUILD_X11=ON \
        -DBUILD_SHARED_LIBS=ON && \
    cmake --build /tmp/glfw/build --parallel $(nproc) && \
    cmake --install /tmp/glfw/build && \
    ldconfig && \
    rm -rf /tmp/glfw

# ── Generate & install GLAD (OpenGL 3.3 Core) ───────────────────────────────
# glad2 is the pip-installable generator; we output the loader into /usr/local
# so every project can #include <glad/gl.h> and link against the glad source.
RUN pip3 install glad2 --break-system-packages && \
    glad --api gl:core=3.3 --out-path /tmp/glad c && \
    # Headers  → /usr/local/include/glad/ & /usr/local/include/KHR/
    cp -r /tmp/glad/include/* /usr/local/include/ && \
    # Glad source → a shared location projects can compile in
    mkdir -p /usr/local/src/glad && \
    cp /tmp/glad/src/gl.c /usr/local/src/glad/gl.c && \
    rm -rf /tmp/glad

# ── noVNC + websockify ───────────────────────────────────────────────────────
RUN git clone https://github.com/novnc/noVNC.git /opt/novnc && \
    git clone https://github.com/novnc/websockify.git /opt/novnc/utils/websockify && \
    ln -s /opt/novnc/vnc.html /opt/novnc/index.html

EXPOSE 6080

# ── Supervisor config ────────────────────────────────────────────────────────
RUN mkdir -p /etc/supervisor/conf.d /var/supervisor
RUN chown -R vscode /var/supervisor
COPY supervisord-novnc.conf /etc/supervisor/conf.d/supervisord-novnc.conf

# ── Shell environment ────────────────────────────────────────────────────────
RUN echo "export DISPLAY=:0" >> /home/vscode/.bashrc && \
    echo "export CLASSPATH=/var/libs/stdlib.jar:." >> /home/vscode/.bashrc

# ── Optional: reinstall CMake from source ────────────────────────────────────
COPY ./reinstall-cmake.sh /tmp/
RUN if [ "${REINSTALL_CMAKE_VERSION_FROM_SOURCE}" != "none" ]; then \
        chmod +x /tmp/reinstall-cmake.sh && \
        /tmp/reinstall-cmake.sh ${REINSTALL_CMAKE_VERSION_FROM_SOURCE}; \
    fi && \
    rm -f /tmp/reinstall-cmake.sh