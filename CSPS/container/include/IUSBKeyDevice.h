/************************************************************
* Copyright (C): 
* FileName:  IUSBKeyDevice.h
* Author: Wang Yi
* Date: 2025/04/08           
* Version: A001
* Description:
* History:         
* <author>     <time>      <version>  <desc>
*Wang Yi        2025/04/08  A001        build this moudle         
**************************************************************/
#ifndef IUSBKEYDEVICE_H
#define IUSBKEYDEVICE_H

#include "InnerSIC.h"

class IUSBKeyDevice : public InnerSIC{
public:
    // 设备管理
    /**
     * @brief SKF_EnumDev
     * @param bpresent
     * @param saNameList
     * @param pulSize
     * @return
     */
    virtual int SKF_EnumDev(int bpresent,
                            U8* saNameList,
                            U32 *pulSize) = 0;
    /**
     * @brief SKF_ConnectDev
     * @param szName
     * @param phDev
     * @return
     */
    virtual int SKF_ConnectDev(U8* szName,
                               HANDLE *phDev) = 0;
    /**
     * @brief SKF_DisConnectDev
     * @param hDev
     * @return
     */
    virtual int SKF_DisConnectDev(HANDLE hDev) = 0;

    // 访问控制
    /**
     * @brief SKF_VerifyPIN
     * @param hApplication
     * @param ulPINType
     * @param szPin
     * @param pulRetryCount
     * @return
     */
    virtual int SKF_VerifyPIN(HANDLE hApplication,
                              U32 ulPINType,
                              U8* szPin,
                              U32 *pulRetryCount) = 0;

    // 应用管理
    /**
     * @brief SKF_OpenApplication
     * @param hDev
     * @param szAppName
     * @param hApplication
     * @return
     */
    virtual int SKF_OpenApplication(HANDLE hDev,
                                    U8* szAppName,
                                    HANDLE *hApplication) = 0;
    /**
     * @brief SKF_CloseApplication
     * @param hApplication
     * @return
     */
    virtual int SKF_CloseApplication(HANDLE hApplication) = 0;

    // 容器管理
    /**
     * @brief SKF_OpenContainer
     * @param hApplication
     * @param szContainerName
     * @param phContainer
     * @return
     */
    virtual int SKF_OpenContainer(HANDLE hApplication,
                                  U8* szContainerName,
                                  HANDLE *phContainer) = 0;
    /**
     * @brief SKF_CloseContainer
     * @param hContainer
     * @return
     */
    virtual int SKF_CloseContainer(HANDLE hContainer) = 0;

    /**
     * @brief SKF_ExportCertificate
     * @param hContainer
     * @param bSignFlag
     * @param pbCert
     * @param pulCertLen
     * @return
     */
    virtual int SKF_ExportCertificate(HANDLE hContainer,
                                      int bSignFlag,
                                      U8* pbCert,
                                      U32 *pulCertLen) = 0;

    // 密码服务
    /**
     * @brief SKF_ExportPublicKey
     * @param hContainer
     * @param bSignFlag
     * @param pbBlob
     * @param pulBlobLen
     * @return
     */
    virtual int SKF_ExportPublicKey(HANDLE hContainer,
                                    int bSignFlag,
                                    U8 *pbBlob,
                                    U32 *pulBlobLen) = 0;
    /**
     * @brief SKF_ECCSignData
     * @param hContainer
     * @param pbData
     * @param ulDataLen
     * @param pSignature
     * @return
     */
    virtual int SKF_ECCSignData(HANDLE hContainer,
                                U8 *pbData,
                                U32 ulDataLen,
                                PECCSIGNATURE pSignature) = 0;
    /**
     * @brief SKF_ECCVerify
     * @param hDev
     * @param pECCPubKeyBlob
     * @param pbData
     * @param ulDataLen
     * @param pSignature
     * @return
     */
    virtual int SKF_ECCVerify(HANDLE hDev,
                              ECCPUBLICKEY *pECCPubKeyBlob,
                              U8 *pbData,
                              U32 ulDataLen,
                              PECCSIGNATURE pSignature) = 0;
    /**
     * @brief SKF_DigestInit
     * @param hDev
     * @param ulAlgID
     * @param pPubKey
     * @param pucID
     * @param ulIDLen
     * @param phHash
     * @return
     */
    virtual int SKF_DigestInit(HANDLE hDev,
                               AlgorithmId ulAlgID,
                               ECCPUBLICKEY *pPubKey,
                               unsigned char *pucID,
                               U32 ulIDLen,
                               HANDLE *phHash) = 0;
    /**
     * @brief SKF_DigestUpdate
     * @param hHash
     * @param pbData
     * @param ulDataLen
     * @return
     */
    virtual int SKF_DigestUpdate(HANDLE hHash,
                                 U8 *pbData,
                                 U32  ulDataLen) = 0;
    /**
     * @brief SKF_DigestFinal
     * @param hHash
     * @param pHashData
     * @param pulHashLen
     * @return
     */
    virtual int SKF_DigestFinal(HANDLE hHash,
                                U8 *pHashData,
                                U32  *pulHashLen) = 0;
    /**
     * @brief SKF_CloseHandle
     * @param hHandle
     * @return
     */
    virtual int SKF_CloseHandle(HANDLE hHandle) = 0;

    virtual int SKF_EnumApplication(HANDLE hDev, U8* szAppName, U32* ulAppNameLen) = 0;

    virtual int SKF_EnumContainer(HANDLE hApp, U8* szContName, U32* ulContName) = 0;

	virtual ~IUSBKeyDevice() {};
};

#endif // IUSBKEYDEVICE_H
