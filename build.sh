#!/bin/bash

# C++ GUI Toolkit 构建脚本
# 支持 macOS、Linux 和 Windows (通过 WSL)

set -e  # 遇到错误时退出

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

echo "✅ 构建完成！"

# 显示可执行文件位置
if [[ "$OSTYPE" == "darwin"* ]]; then
    # macOS
    EXECUTABLE="./bin/cpp-gui-toolkit.app/Contents/MacOS/cpp-gui-toolkit"
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    # Linux
    EXECUTABLE="./bin/cpp-gui-toolkit"
elif [[ "$OSTYPE" == "msys" ]] || [[ "$OSTYPE" == "cygwin" ]]; then
    # Windows
    EXECUTABLE="./bin/cpp-gui-toolkit.exe"
else
    EXECUTABLE="./bin/cpp-gui-toolkit"
fi

if [ -f "$EXECUTABLE" ]; then
    echo "🎉 可执行文件位置: $EXECUTABLE"
    echo "💡 运行命令: $EXECUTABLE"
else
    echo "⚠️  警告: 未找到可执行文件"
fi 