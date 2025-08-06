#!/bin/bash

# C++ GUI Toolkit 构建脚本
# 支持 macOS、Linux 和 Windows (通过 WSL)

set -e  # 遇到错误时退出

OS_NAME="$(uname)"

function deploy_mac() {
    echo "🍏 macOS: 使用 macdeployqt 打包..."
    APP_PATH="./build/bin/cpp-gui-toolkit.app"
    if [ -d "$APP_PATH" ]; then
        if command -v macdeployqt >/dev/null 2>&1; then
            macdeployqt "$APP_PATH" -always-overwrite
            echo "✅ macdeployqt 完成！"
        else
            echo "⚠️  未找到 macdeployqt，请手动打包依赖。"
        fi
    fi
}

function deploy_win() {
    echo "🪟 Windows: 使用 windeployqt 打包..."
    EXE_PATH="./build/bin/cpp-gui-toolkit.exe"
    if [ -f "$EXE_PATH" ]; then
        if command -v windeployqt >/dev/null 2>&1; then
            windeployqt "$EXE_PATH"
            echo "✅ windeployqt 完成！"
        else
            echo "⚠️  未找到 windeployqt，请手动打包依赖。"
        fi
    fi
}

function deploy_linux() {
    echo "🐧 Linux: 使用 linuxdeployqt 打包..."
    BIN_PATH="./build/bin/cpp-gui-toolkit"
    if [ -f "$BIN_PATH" ]; then
        if command -v linuxdeployqt >/dev/null 2>&1; then
            linuxdeployqt "$BIN_PATH" -appimage || linuxdeployqt "$BIN_PATH"
            echo "✅ linuxdeployqt 完成！"
        else
            echo "⚠️  未找到 linuxdeployqt，请手动打包依赖。"
        fi
    fi
}

echo "🚀 开始构建 C++ GUI Toolkit..."

# 检查是否在项目根目录
if [ ! -f "CMakeLists.txt" ]; then
    echo "❌ 错误: 请在项目根目录运行此脚本"
    exit 1
fi

# 创建构建目录
echo "📁 创建构建目录..."
rm -rf build
mkdir -p build
cd build

# 配置项目
echo "⚙️  配置项目..."
cmake ..

# 构建项目
echo "🔨 构建项目..."
cmake --build . -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

cd ..

echo "✅ 构建完成！"

# 平台适配打包
if [[ "$OS_NAME" == "Darwin" ]]; then
    deploy_mac
elif [[ "$OS_NAME" == "Linux" ]]; then
    deploy_linux
elif [[ "$OS_NAME" =~ MINGW|MSYS|CYGWIN ]]; then
    deploy_win
else
    echo "⚠️  未知平台，请手动打包依赖。"
fi

# 显示可执行文件位置
if [[ "$OS_NAME" == "Darwin" ]]; then
    EXECUTABLE="./build/bin/cpp-gui-toolkit.app/Contents/MacOS/cpp-gui-toolkit"
elif [[ "$OS_NAME" == "Linux" ]]; then
    EXECUTABLE="./build/bin/cpp-gui-toolkit"
elif [[ "$OS_NAME" =~ MINGW|MSYS|CYGWIN ]]; then
    EXECUTABLE="./build/bin/cpp-gui-toolkit.exe"
else
    EXECUTABLE="./build/bin/cpp-gui-toolkit"
fi

if [ -f "$EXECUTABLE" ]; then
    echo "🎉 可执行文件位置: $EXECUTABLE"
    echo "💡 运行命令: $EXECUTABLE"
else
    echo "⚠️  警告: 未找到可执行文件"
fi 