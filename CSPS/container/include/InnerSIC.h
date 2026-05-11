/************************************************************
* Copyright (C): 
* FileName:  InnerSIC.h
* Author: Wang Yi
* Date: 2025/04/08           
* Version: A001
* Description:
* History:         
* <author>     <time>      <version>  <desc>
*Wang Yi        2025/04/08  A001        build this moudle         
**************************************************************/
#ifndef INNERSIC_H
#define INNERSIC_H

#include "InnerSIC_Global.h"
#include "IService.h"
#include "ServiceContainer.h"

class InnerSIC : public IService{
public:
	///
	/// \brief 打开设备
	/// \return                     错误码
	///
	virtual int SDF_OpenDevice() = 0;

	///
	/// \brief 打开会话
	/// \return                     错误码
	///
	virtual int SDF_OpenSession() = 0;

	///
	/// \brief 关闭设备
	/// \return                     错误码
	///
	virtual int SDF_CloseDevice() = 0;

	///
	/// \brief 关闭会话
	/// \return                     错误码
	///
	virtual int SDF_CloseSession() = 0;

	///
	/// \brief 销毁释放设备
	/// \return                     错误码
	///
	virtual int DestroyDevice() = 0;

	virtual ~InnerSIC() {};

protected:

	virtual U32 TranslateAlgorithmId(AlgorithmId algoId) = 0;
};

#endif // INNERSIC_H
