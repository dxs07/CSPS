#pragma once

#include <iostream>
#include <string.h>
#include <tchar.h>

extern"C" _declspec(dllexport) bool Init(int language);

extern"C" _declspec(dllexport) int Login(char* str, bool IsDefaultPassword);

extern"C" _declspec(dllexport) int EditPassword(char* oldPassword, char* newPassword);

extern"C" _declspec(dllexport) char* GetErrorMessage();