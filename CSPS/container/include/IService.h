// IService.h
#pragma once

class IService {
public:
	virtual int DestroyDevice() = 0;
	virtual ~IService() {} 
};