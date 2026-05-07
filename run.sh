gcc HelloTriangle.c /usr/local/src/glad/gl.c \
    -I /usr/local/include \
    -lglfw -lGL -lm -ldl \
    -o Test && \
    ./Test && \
    rm ./Test