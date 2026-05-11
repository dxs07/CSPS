/************************************************************
* Copyright (C): 
* FileName:  InnerSIC_Global.h
* Author: Wang Yi
* Date: 2025/04/08           
* Version: A001
* Description:
* History:         
* <author>     <time>      <version>  <desc>
*Wang Yi        2025/04/08  A001        build this moudle         
**************************************************************/
#ifndef INNERSIC_GLOBAL_H
#define INNERSIC_GLOBAL_H

// 错误码
const int NOFUNCTION = 0xEFFFFFFF;    // 该设备无此函数

// SM4、HMAC、SM3一个包的尺寸
const short PACKETSIZE = 8192;

// 类型声明
typedef unsigned int U32;
typedef unsigned char U8;
typedef void* HANDLE;

// 算法ID
enum AlgorithmId {
	SM4_CBC,
	SM4_GCM,
	SM3,
	SM2_1
};

#define ECC_MAX_BITS 512
#define ECC_MAX_LEN (ECC_MAX_BITS / 8)

/*ECC签名数据结构*/
typedef struct _ECCSIGNATURE{
	U8 r[ECC_MAX_LEN];
	U8 s[ECC_MAX_LEN];
}ECCSIGNATURE, *PECCSIGNATURE;

/*ECC公钥数据结构*/
typedef struct _ECCPUBLICKEY{
	U32	BitLen;
	U8	XCoordinate[ECC_MAX_LEN];
	U8	YCoordinate[ECC_MAX_LEN];
}ECCPUBLICKEY, *PECCPUBLICKEY;


#endif // INNERSIC_GLOBAL_H
