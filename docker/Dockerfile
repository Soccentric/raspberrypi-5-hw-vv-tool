FROM debian:bookworm

ARG UID
ARG GID

# Install build dependencies and utilities
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    wget \
    sudo \
    bash-completion \
    vim \
    nano \
    file \
    && rm -rf /var/lib/apt/lists/*

# Create user with sudo privileges
# We use a generic name 'rpi-user' but map it to the host UID/GID
RUN groupadd -g $GID rpi-user || groupadd -g $GID rpi-user-group
RUN useradd -m -u $UID -g $GID -s /bin/bash -G sudo rpi-user
RUN echo "rpi-user ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers

# Enable tab completion
RUN echo "if [ -f /etc/bash_completion ]; then . /etc/bash_completion; fi" >> /home/rpi-user/.bashrc

USER rpi-user

# Set working directory
WORKDIR /workspace