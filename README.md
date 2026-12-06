# VelyraUtils
## Build Status:
- ** Ubuntu (GCC)**: ![Ubuntu Build](https://github.com/VelyraEngine/VelyraUtils/actions/workflows/ubuntu.yml/badge.svg?branch=main)
- ** Ubuntu ARM64 (GCC)**: ![Ubuntu ARM Build](https://github.com/VelyraEngine/VelyraUtils/actions/workflows/ubuntu-arm.yml/badge.svg?branch=main)
- ** Windows (MSVC)**: ![Windows Build](https://github.com/VelyraEngine/VelyraUtils/actions/workflows/windows.yml/badge.svg?branch=main)

C++ utils for Velyra projects.

## Installation
### Ubuntu 20.04
Install the necessary packages
```shell
sudo apt install gcc g++ cmake git
```
To enjoy faster builds, consider installing the following packages as well.
```shell
sudo apt install ninja-build ccache mold
```

To configure CMake faster, also install these packages
```bash
sudo apt install libgtest-dev libspdlog-dev nlohmann-json3-dev
```
*Note*: These are not mandatory as CMake will fetch them automatically with `FetchContent`, but using system wide packages will be much faster.

### Windows 11
Install MSVC using the installer found on the microsoft webpage.

## Build
The project is build with CMake, optional flags:

- `BUILD_TESTING`: When set to =ON, unit tests are build.