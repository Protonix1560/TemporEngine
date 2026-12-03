
echo -e "\033[92m    //// TEST ////\033[0m\n"

reg_test() {
    cmake --build build/tempor --target $1
}

cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_INSTALL_PREFIX=dist -DBUILD_TESTING=ON -B build/tempor -S . -G "Unix Makefiles" && {
    reg_test interval_union_test
    reg_test contiguous_layout_test
} && ctest --test-dir build/tempor --output-on-failure || exit 1

