
#include "mat/contiguous_layout.hpp"

#include <cstddef>
#include <iostream>
#include <vector>
#include <array>


#define TEST(a, b) do { \
    auto ar = (a); \
    auto br = (b); \
    if (ar != br) { \
        std::cout << "\e[41m" << __LINE__ << ":\e[49m \e[100m" << ar << " \e[31m!=\e[39m " << br << "\e[0m\n"; \
        return 1; \
    } \
} while (0)


int main() {
    {
        contiguous_layout<size_t> l;
        auto res = l.length() == 0 && l.size() == 1;
        TEST(l.length(), 0);
        TEST(l.size(), 0);
    }
    {
        contiguous_layout<size_t> l;
        l.push_back(5);
        l.clear();
        TEST(l.length(), 0);
        TEST(l.size(), 0);
    }
    {
        contiguous_layout<size_t> l;
        l.push_front(10);
        TEST(l.size(), 1);
        TEST(l.length(), 10);
        l.push_back(5);
        TEST(l.size(), 2);
        TEST(l.length(), 15);
        l.insert(l.begin() + 1, 20);
        TEST(l.size(), 3);
        TEST(l.length(), 35);
    }
    {
        contiguous_layout<size_t> l;
        std::vector<size_t> data = {10, 5, 20};
        l.insert(l.begin(), data.begin(), data.end());
        TEST(l.size(), 3);
        TEST(l.length(), 35);
        l.insert(l.end(), data.begin(), data.end());
        TEST(l.size(), 6);
        TEST(l.length(), 70);
    }
    {
        contiguous_layout<size_t> l;
        l.insert(l.begin(), 5, 2);
        TEST(l.size(), 5);
        TEST(l.length(), 10);
        l.insert(l.end(), 3, 100);
        TEST(l.size(), 8);
        TEST(l.length(), 310);
    }
    {
        contiguous_layout<size_t> l;
        l.insert(l.begin(), 5, 1);
        l.insert(l.begin() + 1, 2, 10);
        l.erase(l.begin() + 2);
        TEST(l.size(), 6);
        TEST(l.length(), 15);
        l.erase(l.begin() + 5);
        TEST(l.size(), 5);
        TEST(l.length(), 14);
    }
    {
        contiguous_layout<size_t> l;
        l.insert(l.begin(), 5, 1);
        l.insert(l.begin() + 1, 3, 10);
        l.erase(l.begin() + 1, l.begin() + 4);
        TEST(l.size(), 5);
        TEST(l.length(), 5);
    }
    {
        contiguous_layout<size_t> l;
        l.insert(l.begin(), 10);
        l.insert(l.begin() + 1, 5);
        l.insert(l.begin() + 2, 1);
        TEST(l.length(), 16);
        l.resize(l.begin() + 1, 15);
        TEST(l.size(), 3);
        TEST(l.length(), 26);
        l.resize(l.begin() + 1, 5);
        TEST(l.size(), 3);
        TEST(l.length(), 16);
        l.resize(l.begin(), 5);
        TEST(l.size(), 3);
        TEST(l.length(), 11);
        l.resize(l.begin(), 10);
        TEST(l.size(), 3);
        TEST(l.length(), 16);
    }
    {
        contiguous_layout<long> l;
        l.insert(l.begin(), 10);
        l.insert(l.begin() + 1, 5);
        l.insert(l.begin() + 2, 1);
        l.resize(l.begin() + 1, 15);
        TEST(l.size(), 3);
        TEST(l.length(), 26);
        l.resize(l.begin() + 1, 5);
        TEST(l.size(), 3);
        TEST(l.length(), 16);
        l.resize(l.begin(), 5);
        TEST(l.size(), 3);
        TEST(l.length(), 11);
        l.resize(l.begin(), 10);
        TEST(l.size(), 3);
        TEST(l.length(), 16);
    }
    {
        contiguous_layout<float> l;
        l.insert(l.begin(), 10.0f);
        l.insert(l.begin() + 1, 5.0f);
        l.insert(l.begin() + 2, 1.0f);
        l.resize(l.begin() + 1, 15.0f);
        TEST(l.size(), 3);
        TEST(l.length(), 26.0f);
        l.resize(l.begin() + 1, 5.0f);
        TEST(l.size(), 3);
        TEST(l.length(), 16.0f);
        l.resize(l.begin(), 5.0f);
        TEST(l.size(), 3);
        TEST(l.length(), 11.0f);
        l.resize(l.begin(), 10.0f);
        TEST(l.size(), 3);
        TEST(l.length(), 16.0f);
    }
    {
        contiguous_layout<size_t, std::array<mat::interval<size_t>, 5>> l;
        l.resize(l.begin(), 5);
        l.resize(l.begin() + 1, 1);
        l.resize(l.begin() + 2, 1);
        l.resize(l.begin() + 3, 1);
        l.resize(l.begin() + 4, 2);
        TEST(l.size(), 5);
        TEST(l.length(), 10);
    }
}

