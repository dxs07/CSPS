// CSPS.cpp : 定义 DLL 应用程序的导出函数。
//

#include "stdafx.h"
#include "CSPSimport.h"
#include "CSPS.h"

#define CHENGE_DEFAULT_PASSWORD 1
#define PASSWORD_EXPIRED 2
#define PASSWORD_IS_ABOUT_TO_EXPIRE 3
#define OLD_AND_NEW_PASSWORD_SAME 4
#define COMPLEXITY_INVALID 7

configfile this_config;
unordered_map<string, string> LanguageResource;
string ErrorMessage="Empty Error Message";

bool Init(int language) {
	//读加密配置文件
	string original_context = ReadConfigFile();
	if(original_context.length() ==0)
	{
		return false;//读取文件失败
	}

	//将文件内容中的密文和哈希值分别储存
	int context_len = original_context.length();
	string ciphertext = original_context.substr(0, context_len - 32);
    string hashvalue = original_context.substr(context_len - 32, 32);

	//验证完整性
	bool is_integrity = CheckIntegrity(hashvalue, ciphertext);

	if(!is_integrity)
		return is_integrity;

	//解密
	//string plaitext = DecryptConfigFile(ciphertext);

	//解析文件
	ParseConfigFile(&this_config, ciphertext);

	//读语言包
	GetLanguageResource(&LanguageResource, language);

	return is_integrity;
}

int Login(char* last_change_password_time, bool is_default_password) {

	string last_time = last_change_password_time;

	ErrorMessage="Empty Error Message";

	if(last_time.length() < 10) {
		ErrorMessage = LanguageResource.find("1")->second;
		return CHENGE_DEFAULT_PASSWORD;
	}
	
	//计算密码使用天数
	int days_password_has_used = getTime(last_time);
	
	if((this_config.IsEditDefaultPassword&&is_default_password))
	{
		ErrorMessage = LanguageResource.find("1")->second;
		return CHENGE_DEFAULT_PASSWORD;
	}
	else
	{
		if(days_password_has_used > this_config.PasswordMaxDay)
		{
			ErrorMessage = LanguageResource.find("2")->second;
			return PASSWORD_EXPIRED;
		}
		else if((this_config.PasswordMaxDay - days_password_has_used) < this_config.PasswordNoticeDay)
		{
			ErrorMessage = LanguageResource.find("3")->second;

			int days_before_expire = this_config.PasswordMaxDay - days_password_has_used + 1;
			string str_days_before_expire = to_string(days_before_expire);
			ErrorMessage += str_days_before_expire;

			return PASSWORD_IS_ABOUT_TO_EXPIRE;
		}
		else
		{
			return 0;//无异常
		}
	}
}

int EditPassword(char* oldPasswordChar, char* newPasswordChar) {

	string oldPassword = oldPasswordChar;
	string newPassword = newPasswordChar;

	ErrorMessage="Empty Error Message";
	//验证新旧密码是否相同
	bool IsDiff;

	if(oldPassword == md5(newPassword))
	{
		IsDiff = true;
	}
	else
	{
		IsDiff = false;
	}

	//验证新密码复杂度是否符合要求
	smatch result;
	bool ismatch = regex_match(newPassword,result,regex(this_config.PasswordRex));

	if(IsDiff)
	{
		ErrorMessage = LanguageResource.find("4")->second;
		return OLD_AND_NEW_PASSWORD_SAME;
	}
	else
	{
		if(!ismatch)
		{
			ErrorMessage = LanguageResource.find("7")->second;
			return COMPLEXITY_INVALID;
		}
		else
		{
			return 0;//新密码符合要求
		}
	}
}

char* GetErrorMessage() {
	int len = ErrorMessage.length();

	char* ErrorMessageChar = new char[len+1];

	for(int i = 0; i < len; i++)
	{
		ErrorMessageChar[i] = ErrorMessage[i];
	}

	ErrorMessageChar[len] = '\0';

	return ErrorMessageChar;
}