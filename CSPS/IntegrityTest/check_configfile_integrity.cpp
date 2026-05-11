#include "stdafx.h"
#include "check_configfile_integrity.h"

bool CheckIntegrity(string configfile_CRC, string file_to_check_integrity) {

	//获取该dll绝对路径
	char dll_path[MAX_PATH] = {0};
	HMODULE hModuleInstance = _AtlBaseModule.GetModuleInstance();
	GetModuleFileNameA(hModuleInstance,dll_path,MAX_PATH);

	//删除路径中的尾随文件名XX.dll
	char* absolute_path = dll_path;
	PathRemoveFileSpecA(absolute_path);

	//路径后添加配置文件名
	string path= absolute_path;
	path += "\\InnerSecConfig.ini";

	//const std::string path = "D:\\myfile\\CSPS_TestDemo3\\Release\\InnerSecConfig.ini";
	ServiceContainer* sc = ServiceContainer::getInstance(path);
	ISecurityDevice* isd = sc->Resolve<ISecurityDevice>("SWSCMDevice");
	//sm3的3个参数
	unsigned char *input = (unsigned char *)file_to_check_integrity.c_str();
	int len = file_to_check_integrity.length();
	unsigned char output[32];
	U32 output_len = 0;
	//sm3
	isd->SDF_HashInit(SM3, NULL, NULL, NULL);
	isd->SDF_HashUpdate(input, len);
	isd->SDF_HashFinal(output, &output_len);
	
	//计算出的CRC转string类型
	string res;
	res.assign((char *)output,32);
	
	int compare_result = configfile_CRC.compare(res);

	if (compare_result == 0) 
		return true;
	else
		return false;
}