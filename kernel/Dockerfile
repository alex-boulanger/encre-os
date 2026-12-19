# Build with --platform linux/amd64: Quill's ARM cross-compiler is an x86 program.
FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends \
    git ca-certificates make gcc libc6-dev bc perl xz-utils lzop u-boot-tools file \
    && rm -rf /var/lib/apt/lists/*
