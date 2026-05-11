#pragma once
#pragma warning(disable:4996)

#pragma comment(lib,"ReadFile.lib")
#pragma comment(lib,"DecriptFile.lib")
#pragma comment(lib,"ParseFile.lib")
#pragma comment(lib,"IntegrityTest.lib")
#pragma comment(lib,"LanguageResource.lib")

#include <iostream>
#include <fstream>
#include <sstream>
#include <Windows.h>
#include <math.h>
#include <unordered_map>
#include <regex>
#include "tinyxml2.h"
#include "sm3.h"
#include "sm4.h"
#include "get_time.h"
#include "md5.h"

using namespace std;

struct configfile {
	string crc;
	int PasswordLength;
	string PasswordRex;
	bool IsEditDefaultPassword;
	int PasswordMaxDay;
	int PasswordNoticeDay;
};


extern"C" _declspec(dllimport) string ReadConfigFile();
extern"C" _declspec(dllimport) string DecryptConfigFile(string encrypted_file);
extern"C" _declspec(dllimport) string ParseConfigFile(configfile *this_config, string decrypted_file);
extern"C" _declspec(dllimport) bool CheckIntegrity(string configfile_CRC, string file_to_check_integrity);
extern"C" _declspec(dllimport) void GetLanguageResource(unordered_map<string,string> *LanguageResource, int language);