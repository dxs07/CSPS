#include "stdafx.h"
#include "decrypt_configfile.h"

string DecryptConfigFile(string encrypted_file){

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
	
	HANDLE keyhandle = NULL;
	U8 keyarray[16] = {0};

	//密钥长度固定为16
	unsigned char key[16] = {0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc};
	unsigned char iv[16] = {0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc};
	sm4_context ctx;

	int len = encrypted_file.length();
	U32 output_len = 0;

	unsigned char *input = new unsigned char[len];
	unsigned char *output = new unsigned char[len];

	for(int i = 0; i < len; i++) {
		input[i] = encrypted_file[i];
	}

	//decrypt testing
	isd->SDF_GetSymmKeyHandle(0, &keyhandle);
	isd->SDF_Decrypt(keyhandle, SM4_CBC,iv, input, len, output, &output_len);
	//sm4_setkey_dec(&ctx, key);
	//sm4_crypt_cbc(&ctx, 0, len, iv, input, output);
	
	string decrypted_file;
	decrypted_file.assign((char*)output,output_len);
	return decrypted_file;
}