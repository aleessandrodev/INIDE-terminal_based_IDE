#pragma once
#include <cstdio>
#include <string>

extern std::vector<std::string>lineError;

void setOutput(std::string command, const char* type);
void cppError(std::string output);
void checkError();
