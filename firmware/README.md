## 固件

HoloSpin-H743 固件源码位于 `HoloSpin-H743/`，其中包含 STM32CubeMX 配置和 HAL 应用源码。

`RuiJiH743-v1.1.zip` 中仅提供预编译 `.hex` 固件，适合直接烧录；源工程的完整构建说明应与实际使用的 IDE 或 CubeIDE/CMake 工程一同维护。

## 安卓APK 

`HoloSpin-HGC.apk` 是可直接安装的 Android 控制端。

`HoloSpin-HGC.zip` 为对应 Android 源码归档。

## 上位机

`RuiJi.Slice-master.zip` 为 PC 切片工具源码归档。

解压源码后，建议在归档内建立明确的构建说明，包括：

- 编译工具与版本
- Android Gradle / SDK 要求
- C# / .NET SDK 要求
- 打包或烧录步骤
- 固件与上位机使用的通信协议和帧格式
