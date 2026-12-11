#pragma once
#include <iostream>
#include <string>
#include <cstdlib>

inline void showImage(const std::string& path)
{
    std::string command = "chafa --size=60x20 \"" + path + "\"";
    std::system(command.c_str());
}
