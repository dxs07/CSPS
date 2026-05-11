cmake_minimum_required(VERSION 3.15)
project(MyProject)

# 启用编译命令数据库生成
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_COMPILER "clang")
set(CMAKE_CXX_COMPILER "clang++")
# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 自动查找源文件
file(GLOB_RECURSE SOURCES
        "./build/CMakeFiles/4.0.2/CompilerIdCXX/CMakeCXXCompilerId.cpp"
    "./CSPS/CSPS.cpp"
    "./CSPS/dllmain.cpp"
    "./CSPS/get_time.cpp"
    "./CSPS/md5.cpp"
    "./CSPS/sm3.cpp"
    "./CSPS/sm4.cpp"
    "./CSPS/stdafx.cpp"
    "./CSPS/tinyxml2.cpp"
    "./DecriptFile/decrypt_configfile.cpp"
    "./DecriptFile/dllmain.cpp"
    "./DecriptFile/sm4.cpp"
    "./DecriptFile/stdafx.cpp"
    "./IntegrityTest/check_configfile_integrity.cpp"
    "./IntegrityTest/dllmain.cpp"
    "./IntegrityTest/sm3.cpp"
    "./IntegrityTest/stdafx.cpp"
    "./LanguageResource/dllmain.cpp"
    "./LanguageResource/get_language_resource.cpp"
    "./LanguageResource/stdafx.cpp"
    "./ParseFile/dllmain.cpp"
    "./ParseFile/parse_configfile.cpp"
    "./ParseFile/stdafx.cpp"
    "./ParseFile/tinyxml2.cpp"
    "./ReadFile/dllmain.cpp"
    "./ReadFile/read_configfile.cpp"
    "./ReadFile/stdafx.cpp"
    "./container/include/InnerSIC.h"
    "./container/include/InnerSIC_Global.h"
    "./container/include/ISecurityDevice.h"
    "./container/include/IService.h"
    "./container/include/IUSBKeyDevice.h"
    "./container/include/ServiceContainer.h"
    "./CSPS/CSPS.h"
    "./CSPS/CSPSimport.h"
    "./CSPS/get_time.h"
    "./CSPS/md5.h"
    "./CSPS/sm3.h"
    "./CSPS/sm4.h"
    "./CSPS/stdafx.h"
    "./CSPS/targetver.h"
    "./CSPS/tinyxml2.h"
    "./DecriptFile/decrypt_configfile.h"
    "./DecriptFile/sm4.h"
    "./DecriptFile/stdafx.h"
    "./DecriptFile/targetver.h"
    "./IntegrityTest/check_configfile_integrity.h"
    "./IntegrityTest/sm3.h"
    "./IntegrityTest/stdafx.h"
    "./IntegrityTest/targetver.h"
    "./LanguageResource/get_language_resource.h"
    "./LanguageResource/stdafx.h"
    "./LanguageResource/targetver.h"
    "./ParseFile/parse_configfile.h"
    "./ParseFile/stdafx.h"
    "./ParseFile/targetver.h"
    "./ParseFile/tinyxml2.h"
    "./ReadFile/read_configfile.h"
    "./ReadFile/stdafx.h"
    "./ReadFile/targetver.h"
)

# 创建可执行文件
add_executable($MyProject ${SOURCES})

# 包含目录
target_include_directories(MyProject PRIVATE
        CSPS
    DecriptFile
    IntegrityTest
    LanguageResource
    ParseFile
    ReadFile
    container/include
    include
)
