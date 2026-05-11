#include "stdafx.h"
#include "parse_configfile.h"

string ParseConfigFile(configfile *this_config, string decrypted_file){

	(*this_config).crc = "00000000";

	string false_return = "parse file error";

	tinyxml2::XMLDocument docXml;

	tinyxml2::XMLError errXml = docXml.Parse(decrypted_file.c_str());

	if (tinyxml2::XML_SUCCESS == errXml) {
		
		tinyxml2::XMLElement* elemRoot = docXml.RootElement();

		if (elemRoot) {
			//PasswordRex
			tinyxml2::XMLElement* element = elemRoot->FirstChildElement();
			if (element == NULL || strcmp(element->Value(),"PasswordRex"))
				return false_return;
			const char* PasswordRex = element->GetText();
			(*this_config).PasswordRex = PasswordRex;

			//IsEditDefaultPassword
			element = element->NextSiblingElement();
			if (element == NULL || strcmp(element->Value(),"IsEditDefaultPassword"))
				return false_return;
			const char* IsEditDefaultPassword = element->GetText();
			if(strcmp(IsEditDefaultPassword,"true") == 0)
				(*this_config).IsEditDefaultPassword = true;
			else
				(*this_config).IsEditDefaultPassword = false;

			//PasswordMaxDay
			element = element->NextSiblingElement();
			if (element == NULL || strcmp(element->Value(),"PasswordMaxDay"))
				return false_return;
			const char* PasswordMaxDay = element->GetText();
			(*this_config).PasswordMaxDay = atoi(PasswordMaxDay);

			//PasswordNoticeDay
			element = element->NextSiblingElement();
			if (element == NULL || strcmp(element->Value(),"PasswordNoticeDay"))
				return false_return;
			const char* PasswordNoticeDay = element->GetText();
			(*this_config).PasswordNoticeDay = atoi(PasswordNoticeDay);
		}

	}

	tinyxml2::XMLPrinter printer;
	docXml.Print(&printer);

	string file_to_check_integrity = printer.CStr();
	return file_to_check_integrity;
}