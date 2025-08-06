# 创建主窗口库
add_library(mainwindow_lib STATIC
    MainWindow.cpp
    MainWindow.h
    widgets/Md5Widget.cpp
    widgets/Md5Widget.h
    widgets/UuidWidget.cpp
    widgets/UuidWidget.h
    widgets/TimestampWidget.cpp
    widgets/TimestampWidget.h
)

# 设置包含目录
target_include_directories(mainwindow_lib 
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接 Qt 库
target_link_libraries(mainwindow_lib 
    PRIVATE 
    Qt${QT_VERSION}::Core 
    Qt${QT_VERSION}::Widgets
) 