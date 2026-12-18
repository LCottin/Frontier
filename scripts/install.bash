sudo apt install -y libc++-18-dev libc++abi-18-dev libgtest-dev cmake ninja-build gcc-14 g++-14 pipx mingw-w64 ccache clang-tidy-18
pipx install --force 'gcovr==8.8'
pipx ensurepath
cd /usr/src/gtest
sudo cmake .
sudo make -j
sudo cp lib/libgtest.a /usr/lib
sudo cp lib/libgtest_main.a /usr/lib
