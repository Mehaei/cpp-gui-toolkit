cmake_minimum_required(VERSION 3.16)
project(cpp-gui-toolkit VERSION 1.0.0 LANGUAGES CXX)

# 设置 C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 查找 Qt 6 或 Qt 5
find_package(Qt6 COMPONENTS Core Widgets REQUIRED)
if(Qt6_FOUND)
    message(STATUS "Using Qt6")
    set(QT_VERSION 6)
else()
    find_package(Qt5 COMPONENTS Core Widgets REQUIRED)
    if(Qt5_FOUND)
        message(STATUS "Using Qt5")
        set(QT_VERSION 5)
    else()
        message(FATAL_ERROR "Neither Qt6 nor Qt5 found. Please install Qt.")
    endif()
endif()

# 启用自动 MOC、UIC、RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 添加子目录
add_subdirectory(app)
add_subdirectory(lib)

# 跨平台图标适配
set(APP_ICON_MAC assets/appicon.icns)
set(APP_ICON_WIN assets/appicon.ico)
set(APP_ICON_LINUX assets/appicon.png)

set(EXTRA_RESOURCES)

if(APPLE)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${APP_ICON_MAC})
        set(MACOSX_BUNDLE_ICON_FILE appicon.icns)
        set_source_files_properties(${APP_ICON_MAC} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
        list(APPEND EXTRA_RESOURCES ${APP_ICON_MAC})
        message(STATUS "Using macOS app icon: ${APP_ICON_MAC}")
    else()
        message(WARNING "No macOS app icon found, using default.")
    endif()
elseif(WIN32)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${APP_ICON_WIN})
        set(WIN_ICON_RC ${CMAKE_BINARY_DIR}/appicon.rc)
        file(WRITE ${WIN_ICON_RC} "IDI_ICON1 ICON DISCARDABLE \"${CMAKE_SOURCE_DIR}/${APP_ICON_WIN}\"\n")
        set_source_files_properties(${WIN_ICON_RC} PROPERTIES HEADER_FILE_ONLY TRUE)
        set(APP_ICON_RESOURCE ${WIN_ICON_RC})
        message(STATUS "Using Windows app icon: ${APP_ICON_WIN}")
    else()
        message(WARNING "No Windows app icon found, using default.")
    endif()
elseif(UNIX)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${APP_ICON_LINUX})
        message(STATUS "Using Linux app icon: ${APP_ICON_LINUX}")
        # Linux图标主要用于.desktop文件和AppImage
        list(APPEND EXTRA_RESOURCES ${APP_ICON_LINUX})
    else()
        message(WARNING "No Linux app icon found, using default.")
    endif()
endif()

# 创建可执行文件
if(WIN32 AND APP_ICON_RESOURCE)
    add_executable(${PROJECT_NAME} WIN32 main.cpp ${APP_ICON_RESOURCE})
else()
    add_executable(${PROJECT_NAME} main.cpp ${EXTRA_RESOURCES})
endif()

# 链接库
target_link_libraries(${PROJECT_NAME} 
    PRIVATE 
    Qt${QT_VERSION}::Core 
    Qt${QT_VERSION}::Widgets
    date_utils
    mainwindow_lib
)

# 设置包含目录
target_include_directories(${PROJECT_NAME} 
    PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

# 平台特定设置
if(WIN32)
    # Windows 特定设置
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
elseif(APPLE)
    # macOS 特定设置
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist
    )
endif()

# 安装规则
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION .
) 