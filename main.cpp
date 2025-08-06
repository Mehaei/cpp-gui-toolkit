/*
 * @Author: 胖胖很瘦
 * @Date: 2025-08-06 11:36:07
 * @LastEditors: 胖胖很瘦
 * @LastEditTime: 2025-08-06 11:49:37
 */
#include <QApplication>
#include <QStyleFactory>
#include "app/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 设置应用程序信息
    app.setApplicationName("C++ GUI Toolkit");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("C++ GUI Toolkit");
    
    // 设置应用程序样式（可选）
    #ifdef Q_OS_WIN
        app.setStyle(QStyleFactory::create("Fusion"));
    #endif
    
    // 创建并显示主窗口
    MainWindow window;
    window.show();
    
    return app.exec();
} 