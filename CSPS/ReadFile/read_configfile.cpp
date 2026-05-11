// ReadFile.cpp : 定义 DLL 应用程序的导出函数。
//

#include "stdafx.h"
#include "read_configfile.h"

string ReadConfigFile() {
	//获取该dll绝对路径
	char dll_path[MAX_PATH] = {0};
	HMODULE hModuleInstance = _AtlBaseModule.GetModuleInstance();
	GetModuleFileNameA(hModuleInstance,dll_path,MAX_PATH);

	//删除路径中的尾随文件名XX.dll
	char* absolute_path = dll_path;
	PathRemoveFileSpecA(absolute_path);

	//路径后添加配置文件名
	string configfile_path= absolute_path;
	configfile_path += "\\ConfigFile.txt";

	//const char* path = configfile_path.c_str();

	ifstream read_configfile(configfile_path.c_str(), ios_base::binary);

	if(!read_configfile.is_open())
	{
		return "error";
	}

	ostringstream encrypted_file;
    char ch;
   
    while (encrypted_file && read_configfile.get(ch)) {
        encrypted_file.put(ch);
    }

    return encrypted_file.str();
}

