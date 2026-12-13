FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential libclang-rt-18-dev clang valgrind python3 make gdb \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /a7
