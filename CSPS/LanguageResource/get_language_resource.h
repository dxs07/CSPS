#pragma once
#pragma warning(disable:4996)

#include <iostream>
#include <Windows.h>
#include <unordered_map>
#include <string>

using namespace std;

extern "C" _declspec(dllexport) void GetLanguageResource(unordered_map<string,string> *LanguageResource, int language);