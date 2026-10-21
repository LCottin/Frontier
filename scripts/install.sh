apt install -y libc++-18-dev libc++abi-18-dev libgtest-dev cmake ninja-build
cd /usr/src/gtest
cmake .
make -j
cp lib/libgtest.a /usr/lib
cp lib/libgtest_main.a /usr/lib
