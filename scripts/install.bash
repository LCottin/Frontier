sudo apt install -y libc++-18-dev libc++abi-18-dev libgtest-dev cmake ninja-build
cd /usr/src/gtest
sudo cmake .
sudo make -j
sudo cp lib/libgtest.a /usr/lib
sudo cp lib/libgtest_main.a /usr/lib
