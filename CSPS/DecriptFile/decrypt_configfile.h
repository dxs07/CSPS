#pragma once
#include <iostream>
#include "sm4.h"
#include "ISecurityDevice.h"
#include <atlbase.h>

using namespace std;

extern"C" _declspec(dllexport) string DecryptConfigFile(string encrypted_file);