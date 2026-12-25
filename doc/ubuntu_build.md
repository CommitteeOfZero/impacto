# Build instructions based on Ubuntu 24.04 LTS

You can use the following shell script for getting dependencies and setting up first time build on Ubuntu.

First time setup for installing dependencies, vcpkg, and cloning impacto.   

```shell
# Build instructions based on Ubuntu 24.04 LTS

# Install required programs and dependencies
sudo apt update
sudo apt -y install \
  git \
  cmake \
  ninja-build \
  build-essential \
  libstdc++6 \
  nasm \
  curl \
  zip \
  pkg-config \
  autoconf \
  autoconf-archive \
  automake \
  libtool \
  libx11-dev \
  libxft-dev \
  libxext-dev \
  libwayland-dev \
  libxkbcommon-dev \
  libegl1-mesa-dev \
  libgles2-mesa-dev \
  libibus-1.0-dev \
  xcb \
  libxrandr-dev \
  libdrm-dev \
  libgbm-dev \
  libxcursor-dev \
  python3.12-venv \
  gnome-desktop-testing \
  libasound2-dev \
  libpulse-dev \
  libaudio-dev \
  libfribidi-dev \
  libjack-dev \
  libsndio-dev \
  libxfixes-dev \
  libdbus-1-dev \
  libudev-dev \
  libthai-dev \
  libusb-1.0-0-dev \
  libxi-dev \
  libxss-dev \
  libxtst-dev \
  libpipewire-0.3-dev

# Note: The CMake version available from your system package manager may be out of date, check the version with "cmake --version", 
# and if it's lower than the version in CMakeLists, update it to match.

# Clone vcpkg
git clone https://github.com/microsoft/vcpkg.git
./vcpkg/bootstrap-vcpkg.sh
# Set VCPKG_ROOT env var on user startup, needed for cmake to find the vcpkg toolchain, change .bashrc to match whatever shell is your default
echo "export VCPKG_ROOT=\"$(pwd)/vcpkg\"" >> ~/.bashrc
source ~/.profile

# Clone impacto 
git clone https://github.com/CommitteeOfZero/impacto.git
```

Once this is done, from now on you can just enter the impacto directory and build using CMake.
```shell
cd impacto
# for building release /w symbols build
cmake --preset Release && cmake --build --preset Release
# for building debug build
cmake --preset Debug && cmake --build --preset Debug
```
Once built, files should be installed to the `install` directory. Follow instructions in [getting_started](doc/getting_started.md) on where to place game files and resources.

You can also customize additional CMake options by creating a file called `CMakeUserPresets.json` (it's gitignored)
based off of the existing `CMakePresets.json`. This will allow you to customize settings such as enabling warnings, install directory. 
Make sure preset names are different from the original presets. 