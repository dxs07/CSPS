/************************************************************
* Copyright (C): 
* FileName:  ISecurityDevice.h
* Author: Wang Yi
* Date: 2025/04/08           
* Version: A001
* Description:
* History:         
* <author>     <time>      <version>  <desc>
*Wang Yi        2025/04/08  A001        build this moudle         
**************************************************************/
#ifndef ISECURITYDEVICE_H
#define ISECURITYDEVICE_H

#include "InnerSIC.h"

class ISecurityDevice : public InnerSIC{
public:
    /**
     * @brief 三步杂凑第一步
     * @param AlgID                算法ID标识
     * @param pucPublicKey         签名者公钥
     * @param pucID                签名者ID
     * @param uiIDLength           签名者ID长度
     * @return
     */
    virtual int SDF_HashInit(AlgorithmId algoId,
                             void* pucPublicKey,
                             U8* pucID,
                             U32 uiIDLength) = 0;

    /**
     * @brief 三步杂凑第二步
     * @param pucData              缓冲区指针，用于存放输入的数据明文
     * @param uiDataLength         输入的数据明文长度
     * @return
     */
    virtual int SDF_HashUpdate(U8* pucData, U32 uiDataLength) = 0;

    /**
     * @brief 三步杂凑第三步
     * @param pucHash              缓冲区数据，用于存放输出的杂凑数据
     * @param puiHashLength        返回杂凑数据的长度
     * @return
     */
    virtual int SDF_HashFinal(U8* pucHash, U32* puiHashLength) = 0;

    /**
     * @brief 生成会话密钥并用密钥加密密钥加密输出
     * @param uiKeyBits            产生的会话密钥长度
     * @param AlgID                算法标识，指定对称加密算法
     * @param uiKEKIndex           存储密钥加密密钥的索引值
     * @param pucKey               缓冲区指针，用于存放返回的密钥密文
     * @param puiKeyLength         返回的密钥密文长度
     * @param phKeyHandle          返回的密钥句柄
     * @return                     错误码
     */
    virtual int SDF_GenerateKeyWithKEK(U32 uiKeyBits,
                                       AlgorithmId algoId,
                                       U32 uiKEKIndex,
                                       U8* pucKey,
                                       U32* puiKeyLength,
                                       HANDLE* phKeyHandle) = 0;

    /**
     * @brief 导入会话密钥并用密钥加密密钥解密
     * @param AlgID                算法标识，指定对称加密算法
     * @param uiKEKIndex           存储密钥加密密钥的索引值
     * @param pucKey               缓冲区指针，用于存放输入的密钥密文
     * @param puiKeyLength         输入的密钥密文长度
     * @param phKeyHandle          返回的密钥句柄
     * @return                     错误码
     */
    virtual int SDF_ImportKeyWithKEK(AlgorithmId algoId,
                                     U32 uiKEKIndex,
                                     U8 *pucKey,
                                     U32 puiKeyLength,
                                     HANDLE* phKeyHandle) = 0;

    /**
     * @brief 销毁会话密钥
     * @param pKeyHandle           密钥句柄
     * @return                     错误码
     */
    virtual int SDF_DestroyKey(HANDLE pKeyHandle) = 0;

    /**
     * @brief 产生随机数
     * @param uiLength             欲获取的随机数长度
     * @param pucRandom            缓冲区指针，用于存放获取的随机数
     * @return                     错误码
     */
    virtual int SDF_GenerateRandom(U32 uiLength,
                                   U8* pucRandom) = 0;
    /**
     * @brief 使用密钥句柄和IV数据对数据进行对称加密
     * @param hKeyHandle           指定的密钥句柄
     * @param AlgID                算法标志，指定对称加密算法
     * @param pucIV                缓冲区指针，存放输入和返回的IV数据
     * @param pucData              缓冲区指针，用于存放输入的数据明文
     * @param uiDataLength         输入的数据明文长度
     * @param pucEncData           缓冲区指针，用于存放输出的数据密文
     * @param puiEncDataLength     输出的数据密文长度
     * @return                     错误码
     */
    virtual int SDF_Encrypt(HANDLE hKeyHandle,
                            AlgorithmId algoId,
                            U8* pucIV,
                            U8* pucData,
                            U32 uiDataLength,
                            U8* pucEncData,
                            U32* puiEncDataLength) = 0;

    /**
     * @brief 使用密钥句柄和IV数据对数据进行对称解密
     * @param hKeyHandle           指定的密钥句柄
     * @param AlgID                算法标志，指定对称加密算法
     * @param pucIV                缓冲区指针，存放输入和返回的IV数据
     * @param pucEncData           缓冲区指针，用于存放输入的数据密文
     * @param uiEncDataLength      输入的数据密文长度
     * @param pucData              缓冲区指针，用于存放输出的数据明文
     * @param puiDataLength        输出的数据明文长度
     * @return                     错误码
     */
    virtual int SDF_Decrypt(HANDLE hKeyHandle,
                            AlgorithmId algoId,
                            U8* pucIV,
                            U8* pucEncData,
                            U32 uiEncDataLength,
                            U8* pucData,
                            U32* puiDataLength) = 0;

    /**
     * @brief 获取存在设备内的密钥句柄
     * @param uiKeyIndex           密钥句柄的位置
     * @param phKeyHandle          密钥句柄
     * @return
     */
    virtual int SDF_GetSymmKeyHandle(U32 uiKeyIndex, HANDLE *phKeyHandle) = 0;

    /**
     * @brief 对称密码算法 GCM 加密认证模式加密数据
     * @param hKeyHandle                密钥句柄
     * @param algoId                    算法标识，仅支持SGD_AES_GCM和SGD_SM4_GCM
     * @param pucIV                     缓冲区指针，用于存放输入的 IV 数据
     * @param uiIVLength                IV数据长度，uiIVLength∈[1, 30720] 且
     *                                      uiIVLength+uiAADLength+uiDataLength<=30720
     * @param pucAAD                    认证数据
     * @param uiAADLength               认证数据长度，uiAADLength∈[0, 30720]且
     *                                      uiIVLength+uiAADLength+uiDataLength<=30720
     * @param pucData                   输入的待加密数据
     * @param uiDataLength              待加密数据长度，uiDataLength∈[1, 30720]且
     *                                      uiIVLength+uiAADLength+uiDataLength<=30720
     * @param pucEncData                输出的密文数据
     * @param puiEncDataLength          密文数据长度
     * @param pucTagData                输出的认证标签数据
     * @param puiTagDataLength          认证标签数据长度
     * @return                          错误码
     */
    virtual int SDF_Encrypt_GCM(HANDLE hKeyHandle,
                                AlgorithmId algoId,
                                U8* pucIV,
                                U32 uiIVLength,
                                U8* pucAAD,
                                U32 uiAADLength,
                                U8* pucData,
                                U32 uiDataLength,
                                U8* pucEncData,
                                U32* puiEncDataLength,
                                U8* pucTagData,
                                U32* puiTagDataLength) = 0;

    /**
     * @brief 对称密码算法GCM加密认证模式解密数据
     * @param hKeyHandle                密钥句柄
     * @param algoId                    算法标识，仅支持SGD_AES_GCM和SGD_SM4_GCM
     * @param pucIV                     缓冲区指针，用于存放输入的 IV 数据
     * @param uiIVLength                IV数据长度，uiIVLength∈[1, 30720] 且
     *                                      uiIVLength+uiAADLength+uiDataLength<=30720
     * @param pucAAD                    认证数据
     * @param uiAADLength               认证数据长度，uiAADLength∈[0, 30720]且
     *                                      uiIVLength+uiAADLength+uiDataLength<=30720
     * @param pucTag                    输入的认证标签数据
     * @param uiTagLength               认证标签数据长度，[1,16]
     * @param pucEncData                待解密的密文数据
     * @param puiEncDataLength          待解密数据长度，uiDataLength∈[1, 30720]且
     *                                      uiIVLength+uiAADLength+uiDataLength<=30720
     * @param pucData                   解密后的数据
     * @param uiDataLength              解密后的数据长度
     * @param puiResult                 输出的认证结果，0为认证失败，1为认证通过
     * @return                          错误码
     */
    virtual int SDF_Decrypt_GCM(HANDLE hKeyHandle,
                                AlgorithmId algoId,
                                U8* pucIV,
                                U32 uiIVLength,
                                U8* pucAAD,
                                U32 uiAADLength,
                                U8* pucTag,
                                U32 uiTagLength,
                                U8* pucEncData,
                                U32 puiEncDataLength,
                                U8* pucData,
                                U32* uiDataLength,
                                U32* puiResult) = 0;
    /**
     * @brief 通过传入密钥句柄和HASH算法ID，对明文数据进行HMAC运算，并返回HMAC结构
     * @param hKeyHandle            指定的密钥句柄
     * @param algoId                指定杂凑算法标识
     * @param pucData               要HMAC运算的明文数据
     * @param uiDataLength          要HMAC运算的明文数据长度
     * @param pucHmac               返回的HMAC数据
     * @param puiHmacLen            返回的HMAC数据长度
     * @return                      错误码
     */
    virtual int SDF_HMAC(HANDLE hKeyHandle,
                         AlgorithmId algoId,
                         U8* pucData,
                         U32 uiDataLength,
                         U8* pucHmac,
                         U32* puiHmacLen) = 0;

    /**
     * @brief 使用外部ECC公钥对ECC签名值进行验证运算
     * @param algoId                算法标识识，指定使用的ECC算法，SGD_SM2_1
     * @param pucPublicKey          外部 ECC 公钥结构
     * @param pucData               缓冲区指针，用于存放外部输入的数据
     * @param uiDataLength          输入的数据长度
     * @param pucSignature          缓冲区指针，用于存放输入的签名值数据
     * @return                      0 成功
     *                              other 错误代码
     */
    virtual int SDF_ExternalVerify_ECC(
            AlgorithmId algoId,
            ECCPUBLICKEY *pucPublicKey,
            U8 * pucData,
            U32 uiDataLength,
            ECCSIGNATURE *pucSignature) = 0;

	virtual ~ISecurityDevice() {};
};

#endif // ISECURITYDEVICE_H
