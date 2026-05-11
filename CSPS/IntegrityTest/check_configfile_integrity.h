#pragma once

#include <iostream>
#include <math.h>
#include "sm3.h"
#include "ISecurityDevice.h"
#include <atlbase.h>

using namespace std;

extern"C" _declspec(dllexport) bool CheckIntegrity(string configfile_CRC, string file_to_check_integrity);