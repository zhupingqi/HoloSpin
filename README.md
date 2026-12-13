# HoloSpin

> 基于旋转 LED 与视觉暂留效应的开源全息 3D 投影装置

![HoloSpin 运行效果](images/01.gif)

[![MCU](https://img.shields.io/badge/MCU-STM32H743-blue)](firmware/HoloSpin-H743/)
[![PCB](https://img.shields.io/badge/PCB-Altium-green)](hardware/)
[![APP](https://img.shields.io/badge/APP-Android-lightgrey)](firmware/HoloSpin-HGC.apk)
[![PC](https://img.shields.io/badge/PC-C%23%20%2F%20.NET-512BD4)](firmware/RuiJi.Slice-master.zip)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue)](LICENSE)

## 项目简介

HoloSpin 通过高速旋转的 LED 阵列利用视觉暂留，在旋转空间中重现三维图像。整套方案包括硬件、嵌入式固件、手机控制、PC 切片工具和 3D 打印结构件。

## 开源内容

| 模块 | 仓库位置 | 内容状态 |
|---|---|---|
| 硬件 | [`hardware/`](hardware/) | 原理图、PCB 工程、BOM 及制造文件 |
| 主控固件 | [`firmware/HoloSpin-H743/`](firmware/HoloSpin-H743/) | STM32H743 源码与 `.ioc` 工程配置 |
| 固件成品 | [`firmware/RuiJiH743-v1.1.zip`](firmware/RuiJiH743-v1.1.zip) | 可烧录固件包 |
| Android 控制端 | [`firmware/HoloSpin-HGC.apk`](firmware/HoloSpin-HGC.apk) | 可安装的 Android 应用 |
| Android 源码 | [`firmware/HoloSpin-HGC.zip`](firmware/HoloSpin-HGC.zip) | Android 项目归档 |
| PC 切片工具 | [`firmware/RuiJi.Slice-master.zip`](firmware/RuiJi.Slice-master.zip) | C# / .NET 工具源码归档 |
| 机械结构 | [`models/`](models/) | STL 打印件 |
| 装配文档 | [`docs/`](docs/) | 接线、BOM、烧录和组装资料 |

压缩包是可直接使用或查看历史源码的归档；如需继续开发，建议后续解压为独立的标准工程目录，并补充对应的构建说明。

## 仓库结构

```text
HoloSpin/
├── hardware/                 # Altium 原理图、PCB 与制造输出
├── firmware/                 # MCU 固件、APP 与上位机归档
│   └── HoloSpin-H743/        # STM32H743 源码
├── models/                   # 3D 打印用 STL
├── docs/                     # BOM、装配、烧录与接线文档
├── images/                   # 效果图、演示图片和演示 GIF
└── LICENSE
```

## 快速开始

1. 阅读 [`docs/BOM.md`](docs/BOM.md)确认物料。
2. 根据 [`docs/README.md`](docs/README.md)中的文档完成 PCB、接线和机械装配。
3. 参考 [`firmware/README.md`](firmware/README.md)准备固件、APP 和上位机。
4. 使用 [`hardware/`](hardware/)中的 Altium 工程或制造文件复刻 PCB。
5. 使用 [`models/`](models/)中的 STL 文件制作机身、支架和固定件。

## 系统组成

```text
PC 切片工具 / Android APP
          |
      蓝牙串口
          |
STM32H743 <-> SD 卡（动画帧数据）
          |
霍尔传感器 + LED 驱动阵列 + 无刷电机
```

- STM32H743负责读取帧数据、控制扫描和旋转同步。
- 霍尔传感器用于检测旋转基准并校正每圈切片位置。
- SD 卡保存全息动画文件。
- 蓝牙模块负责由手机或上位机发送控制数据。
- PC 工具负责生成切片数据；Android APP负责设备控制。

## 安装与复刻

### 硬件

硬件设计使用 Altium Designer 格式。建议优先打开对应目录中的 `.PrjPcb` 工程；目录中的 `Project Outputs` 可作为 PCB 制造参考。

### 固件

H743 工程依赖 STM32 HAL、FatFS 和相应 CubeMX 配置。仓库中的 `.ioc` 可用于在 STM32CubeMX 中重建工程；也可直接使用发布的 `.hex` 文件快速烧录。

### 软件

- Android：直接安装 `firmware/HoloSpin-HGC.apk`，或解压 `HoloSpin-HGC.zip`继续开发。
- 上位机：解压 `RuiJi.Slice-master.zip`并按归档内说明运行或编译。

旋转全息是高速旋转设备，组装和调试时应固定机身、包裹防护罩并远离松散衣物和电缆。供电、布线和机械调速应先低速验证。

## 效果展示

- [YouTube Short 1](https://youtube.com/shorts/9DkobsICISs?si=3pWz7Mw8vQpJoqw0)
- [YouTube Short 2](https://youtube.com/shorts/NBvbbMMFv7Y?si=vaz2pHOAcwdI2C_Z)

## 文档索引

- [零件与 BOM](docs/BOM.md)
- [固件与软件说明](firmware/README.md)
- [硬件目录说明](hardware/README.md)
- [机械结构说明](models/README.md)
- [装配文档目录](docs/README.md)

## 许可证

本项目采用 [Apache License 2.0](LICENSE)。

## 欢迎支持

如果你觉得这个项目对你有帮助，欢迎支持。

![微信收款码](docs/%E6%94%B6%E6%AC%BE%E7%A0%81.jpg)

[PayPal 捐赠](https://www.paypal.com/ncp/payment/EKS3SACZ584BA)

## 致谢

感谢所有对开源硬件和全息显示感兴趣的朋友。
