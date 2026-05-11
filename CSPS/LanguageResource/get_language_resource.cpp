// LanguageResource.cpp : 定义 DLL 应用程序的导出函数。
//

#include "stdafx.h"
#include "get_language_resource.h"

void GetLanguageResource(unordered_map<string,string> *LanguageResource, int language) {

	if (language == 0) {
		(*LanguageResource).insert(pair<string, string>("1","需要修改默认密码"));
		(*LanguageResource).insert(pair<string, string>("2","密码已过期"));
		(*LanguageResource).insert(pair<string, string>("3","密码即将过期,剩余使用天数:"));
		(*LanguageResource).insert(pair<string, string>("4","新旧密码相同"));
		(*LanguageResource).insert(pair<string, string>("7","新密码必须同时包含字母、数字、特殊符号，且长度在8~12"));
	}
	else if (language == 1) {
		(*LanguageResource).insert(pair<string, string>("1","Need to change the default password"));
		(*LanguageResource).insert(pair<string, string>("2","Password has expired"));
		(*LanguageResource).insert(pair<string, string>("3","Password is about to expire,remaining days:"));
		(*LanguageResource).insert(pair<string, string>("4","The old and new passwords are the same"));
		(*LanguageResource).insert(pair<string, string>("7","The new password must contain letters, digits and symbols, and  8~12 characters in length"));
	}
}


