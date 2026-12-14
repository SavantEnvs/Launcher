# syntax=docker/dockerfile:1.7
# Commit image for Launcher (ElyPrismLauncher, a PrismLauncher fork; Qt6 >= 6.8, C++20, CMake).
FROM ghcr.io/savantenvs/base:20261023

ARG COMMIT
ARG REPO_URL
ARG SOURCE_DATE_EPOCH
ARG SANITIZER_FLAGS
ARG COVERAGE_FLAGS=
ARG MAYHEM_JOBS=

# Qt 6.8 and the launcher's other dependencies come from Debian trixie (pinned via SOURCE_DATE_EPOCH).
# gamemode is REQUIRED on Linux by upstream's CMakeLists; cmark needs the CLI package too because
# cmark-targets.cmake references /usr/bin/cmark. qt6-qpa-plugins provides the offscreen platform the
# harnesses that decode icons (QPixmap) run under.
USER root
RUN [ -n "$SOURCE_DATE_EPOCH" ] && repro-sources-list.sh || true ; \
    apt-get update && apt-get install -yq --no-install-recommends \
        cmake ninja-build pkg-config extra-cmake-modules \
        qt6-base-dev qt6-base-dev-tools qt6-networkauth-dev libqt6opengl6-dev qt6-qpa-plugins \
        libcmark-dev cmark libarchive-dev libtomlplusplus-dev libqrencode-dev zlib1g-dev \
        default-jdk-headless libgl-dev gamemode-dev libgamemode0 \
 && rm -rf /var/lib/apt/lists/*
ENV LC_ALL=C.UTF-8 \
    LANG=C.UTF-8 \
    QT_QPA_PLATFORM=offscreen

USER mayhem
WORKDIR /mayhem
COPY --chown=2000:2000 . /mayhem

RUN if [ -x /opt/mayhem/ccache/prefill ]; then /opt/mayhem/ccache/prefill bash mayhem/build.sh; \
    else bash mayhem/build.sh; fi

RUN if [ -f mayhem/test.sh ]; then bash mayhem/test.sh; else echo "no mayhem/test.sh — repo ships no functional tests"; fi

LABEL org.opencontainers.image.source="${REPO_URL}" \
      org.opencontainers.image.revision="${COMMIT}" \
      rlenv.tier="commit" \
      rlenv.source_date_epoch="${SOURCE_DATE_EPOCH}" \
      rlenv.user="mayhem"

USER mayhem
WORKDIR /mayhem
