#!/usr/bin/env bash
# RouteKit build script (MSYS2 MinGW g++)
#
# USAGE (from the project root):
#   bash build.sh         -> builds build/routekit.exe
#   bash build.sh test    -> builds and runs build/run_tests.exe
#   bash build.sh clean   -> deletes build/ (use if something acts weird)
#
# FLAGS EXPLAINED:
#   -std=c++17             use C++17 (needed for the libraries)
#   -Wall -Wextra -Wpedantic  turn on lots of warnings - warnings are free bug reports
#   -g                     include debug info so gdb shows line numbers
#   -Iinclude              look in include/ for "httplib.h" and "json.hpp"
#   -D_WIN32_WINNT=0x0A00  tell Windows headers "target Windows 10+"; httplib
#                          does NOT compile on MinGW without this
#   -lws2_32               link the Windows networking (sockets) library
set -e                     # stop at the first error instead of continuing

export PATH="/c/msys64/mingw64/bin:$PATH"
CXX=g++
CXXFLAGS="-std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -D_WIN32_WINNT=0x0A00"
CORE="src/Product.cpp src/Inventory.cpp src/Machine.cpp src/PullSheet.cpp src/Storage.cpp"

if [ "$1" = "clean" ]; then rm -rf build; echo "Cleaned."; exit 0; fi
mkdir -p build

if [ "$1" = "test" ]; then
  $CXX $CXXFLAGS tests/run_tests.cpp $CORE -o build/run_tests.exe
  ./build/run_tests.exe
  exit $?
fi

# server.o is slow to compile, so only rebuild it when needed.
# It must ALSO rebuild when ANY header changes: if Inventory.h gains a member but
# server.o was compiled with the old layout, the program reads the wrong memory
# and crashes in confusing ways. (That's why we check src/*.h too.)
NEED_SERVER=0
[ -f build/server.o ] || NEED_SERVER=1
for f in src/server.cpp src/*.h include/*; do
  [ -e "$f" ] && [ "$f" -nt build/server.o ] && NEED_SERVER=1
done
if [ $NEED_SERVER = 1 ]; then
  echo "Compiling src/server.cpp (slow once httplib is in, ~8s)..."
  $CXX $CXXFLAGS -c src/server.cpp -o build/server.o
fi

echo "Building RouteKit..."
$CXX $CXXFLAGS src/main.cpp $CORE build/server.o -o build/routekit.exe -lws2_32
echo "Done! Run from the project root:  ./build/routekit.exe"
