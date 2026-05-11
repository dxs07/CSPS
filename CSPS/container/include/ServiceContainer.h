/************************************************************
* Copyright (C): 
* FileName:  ServiceContainer.h
* Author: Wang Yi
* Date: 2025/04/08           
* Version: A001
* Description:
* History:         
* <author>     <time>      <version>  <desc>
*Wang Yi        2025/04/08  A001        build this moudle         
**************************************************************/
#ifndef SERVICECONTAINER_H
#define SERVICECONTAINER_H

#include <windows.h>
#include <string>
#include <map>
#include <vector>

class IService;

// 宏定义用于 DLL 导出/导入
#ifdef SERVICE_CONTAINER_EXPORTS
#define SERVICE_API __declspec(dllexport)
#else
#define SERVICE_API __declspec(dllimport)
#endif

/**
 * @class ServiceContainer
 * @brief 用于注册和解析服务的容器，实现插件动态加载与依赖注入。
 */
class SERVICE_API ServiceContainer {
private:
    // 函数指针类型，指向创建服务对象的函数
    typedef void* (__cdecl *CreateFunc)(void*);

    /**
     * @brief 私有构造函数，禁止外部直接构造，只能通过 getInstance 获取单例。
     * @param configPath 配置文件路径，用于读取动态库信息。
     */
    ServiceContainer(const std::string& configPath);

    /**
     * @brief 析构函数，释放资源。
     */
    ~ServiceContainer();

    // 单例指针
    static ServiceContainer* m_ins;

    // 单例锁，用于线程安全
    static CRITICAL_SECTION m_insLock;

    // 注册表，存储服务名称与创建函数的映射
    std::map<std::string, CreateFunc> m_factoryMap;

    // 加载的动态库句柄，用于后续释放
    std::vector<HMODULE> m_moduleHandles;

    // 配置文件路径
    std::string m_configPath;

    /**
     * @brief 将整数转换为字符串。
     * @param value 要转换的整数。
     * @return 转换后的字符串。
     */
    static std::string IntToString(int value) {
        char buffer[20];
        _itoa_s(value, buffer, 10);
        return std::string(buffer);
    }

public:
    /**
     * @brief 获取 ServiceContainer 单例。
     * @param path 配置文件路径（首次调用时使用）。
     * @return 返回 ServiceContainer 单例指针。
     */
    static ServiceContainer* getInstance(const std::string& path);

    /**
     * @brief 初始化临界区锁。
     */
    static void InitLock();

    /**
     * @brief 删除临界区锁。
     */
    static void DeleteLock();

    /**
     * @brief 注册服务。
     * @tparam T 服务类型。
     * @param name 服务名称。
     * @param createFunc 创建服务实例的函数指针。
     */
    template <typename T>
    void Register(const std::string& name, T* (__cdecl *createFunc)(void*)) {
        m_factoryMap[name] = reinterpret_cast<CreateFunc>(createFunc);
    }

    /**
     * @brief 解析服务实例。
     * @tparam T 服务类型。
     * @param name 服务名称。
     * @return 返回服务实例指针，若未找到则返回 NULL。
     */
    template <typename T>
    T* Resolve(const std::string& name) {
        std::map<std::string, CreateFunc>::iterator it = m_factoryMap.find(name);
        return (it != m_factoryMap.end()) ? static_cast<T*>(it->second(NULL)) : NULL;
    }

private:
    /**
     * @brief 初始化容器（读取配置并加载动态库）。
     */
    void Initialize();

    /**
     * @brief 读取配置文件内容。
     * @param configPath 配置文件路径。
     */
    void ReadConfig(const std::string& configPath);

    /**
     * @brief 加载 DLL 并注册对应服务。
     * @param dllPath DLL 文件路径。
     * @param deviceType 设备或服务类型名称。
     */
    void LoadDevice(const std::string& dllPath, const std::string& deviceType);
};

#endif // SERVICECONTAINER_H
