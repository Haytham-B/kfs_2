FROM debian:bullseye


RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    build-essential \
    nasm \
    grub-pc-bin \
    grub-common \
    xorriso \
    qemu-system-x86 \
    qemu-system-gui \
    mtools \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /kfs