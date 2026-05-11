#pragma once
#include <iostream>
#include "tinyxml2.h"

using namespace std;

struct configfile{
	string crc;
	int PasswordLength;
	string PasswordRex;
	bool IsEditDefaultPassword;
	int PasswordMaxDay;
	int PasswordNoticeDay;
};

extern"C" _declspec(dllexport) string ParseConfigFile(configfile *this_config, string decrypted_file);