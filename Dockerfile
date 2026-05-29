FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
    mpich \
    libmpich-dev \
       build-essential \
       openssh-server \
       ca-certificates \
       ssh \
    && rm -rf /var/lib/apt/lists/*

# Create MPI user
RUN useradd -m -s /bin/bash mpiuser \
    && echo "mpiuser:mpiuser" | chpasswd

# Prepare SSH (generate one keypair baked into image so all containers share it)
RUN mkdir -p /root/.ssh /home/mpiuser/.ssh /var/run/sshd \
    && ssh-keygen -t rsa -b 2048 -f /root/.ssh/id_rsa -N '' \
    && cat /root/.ssh/id_rsa.pub > /root/.ssh/authorized_keys \
    && cat /root/.ssh/id_rsa.pub > /home/mpiuser/.ssh/authorized_keys \
    && chown -R mpiuser:mpiuser /home/mpiuser/.ssh \
    && chmod 600 /root/.ssh/authorized_keys /home/mpiuser/.ssh/authorized_keys

# Disable strict host key checking for SSH client (for lab/testing only)
RUN printf "Host *\n    StrictHostKeyChecking no\n    UserKnownHostsFile=/dev/null\n" > /root/.ssh/config \
    && printf "Host *\n    StrictHostKeyChecking no\n    UserKnownHostsFile=/dev/null\n" > /home/mpiuser/.ssh/config \
    && chown mpiuser:mpiuser /home/mpiuser/.ssh/config \
    && chmod 600 /root/.ssh/config /home/mpiuser/.ssh/config

# Copy source and compile with mpicc
COPY P12_031.c /home/mpiuser/P12_031.c
RUN chown mpiuser:mpiuser /home/mpiuser/P12_031.c \
    && su - mpiuser -c "mpicc -O2 /home/mpiuser/P12_031.c -o /home/mpiuser/p12"

EXPOSE 22

CMD ["/usr/sbin/sshd", "-D"]
