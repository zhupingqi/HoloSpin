# HoloSpin

[中文](#中文) | [English](#english)

> 基于旋转 LED 与视觉暂留效应的开源全息 3D 投影装置
>
> An open-source holographic 3D display based on rotating LEDs and persistence of vision.

![HoloSpin 运行效果 / HoloSpin in action](images/01.gif)

[![MCU](https://img.shields.io/badge/MCU-STM32H743-blue)](firmware/HoloSpin-H743/)
[![PCB](https://img.shields.io/badge/PCB-Altium-green)](hardware/)
[![APP](https://img.shields.io/badge/APP-Android-lightgrey)](firmware/HoloSpin-HGC.apk)
[![PC](https://img.shields.io/badge/PC-C%23%20%2F%20.NET-512BD4)](firmware/RuiJi.Slice-master.zip)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue)](LICENSE)

---

## 中文

### 项目简介

HoloSpin 通过高速旋转的 LED 阵列利用视觉暂留，在旋转空间中重现三维图像。整套方案包括硬件、嵌入式固件、手机控制、PC 切片工具和 3D 打印结构件。

### 开源内容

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

压缩包是可直接使用或查看历史源码的归档。如需继续开发，建议解压为独立的标准工程目录，并补充相应的构建说明。

### 仓库结构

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

### 快速开始

1. 阅读 [`docs/BOM.md`](docs/BOM.md) 确认物料。
2. 根据 [`docs/README.md`](docs/README.md) 中的文档完成 PCB、接线和机械装配。
3. 参考 [`firmware/README.md`](firmware/README.md) 准备固件、APP 和上位机。
4. 使用 [`hardware/`](hardware/) 中的 Altium 工程或制造文件复刻 PCB。
5. 使用 [`models/`](models/) 中的 STL 文件制作机身、支架和固定件。

### 系统组成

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

### 安装与复刻

**硬件**

硬件设计使用 Altium Designer 格式。建议优先打开对应目录中的 `.PrjPcb` 工程；`Project Outputs` 可作为 PCB 制造参考。

**固件**

H743 工程依赖 STM32 HAL、FatFS 和相应 CubeMX 配置。仓库中的 `.ioc` 可用于在 STM32CubeMX 中重建工程；也可直接使用发布的 `.hex` 文件快速烧录。

**软件**

- Android：直接安装 `firmware/HoloSpin-HGC.apk`，或解压 `HoloSpin-HGC.zip`继续开发。
- 上位机：解压 `RuiJi.Slice-master.zip`并按归档内说明运行或编译。

> 安全提示：旋转全息是高速旋转设备。组装和调试时应固定机身、加装防护罩，并远离松散衣物和电缆。供电、布线和机械调速应先低速验证。

### 效果展示

- [YouTube Short 1](https://youtube.com/shorts/9DkobsICISs)
- [YouTube Short 2](https://youtube.com/shorts/NBvbbMMFv7Y)

### 文档索引

- [零件与 BOM](docs/BOM.md)
- [固件与软件说明](firmware/README.md)
- [硬件目录说明](hardware/README.md)
- [机械结构说明](models/README.md)
- [装配文档目录](docs/README.md)

### 许可证

本项目采用 [Apache License 2.0](LICENSE)。

### 欢迎支持

如果你觉得这个项目对你有帮助，欢迎支持。

![微信收款码](docs/%E6%94%B6%E6%AC%BE%E7%A0%81.jpg)

[PayPal 捐赠](https://www.paypal.com/ncp/payment/EKS3SACZ584BA)

### 致谢

感谢所有对开源硬件和全息显示感兴趣的朋友。

---

## English

### Overview

HoloSpin recreates three-dimensional imagery in a rotating volume using an array of high-speed LEDs and persistence of vision. The project includes hardware, embedded firmware, a mobile controller, a PC slicing tool, and 3D-printable mechanical parts.

### Open-source components

| Component | Repository path | Status |
|---|---|---|
| Hardware | [`hardware/`](hardware/) | Schematics, PCB projects, BOM, and manufacturing files |
| Main firmware | [`firmware/HoloSpin-H743/`](firmware/HoloSpin-H743/) | STM32H743 source code and `.ioc` configuration |
| Firmware binary | [`firmware/RuiJiH743-v1.1.zip`](firmware/RuiJiH743-v1.1.zip) | Prebuilt firmware package |
| Android controller | [`firmware/HoloSpin-HGC.apk`](firmware/HoloSpin-HGC.apk) | Installable Android application |
| Android source | [`firmware/HoloSpin-HGC.zip`](firmware/HoloSpin-HGC.zip) | Android project archive |
| PC slicing tool | [`firmware/RuiJi.Slice-master.zip`](firmware/RuiJi.Slice-master.zip) | C# / .NET source archive |
| Mechanical structure | [`models/`](models/) | STL models |
| Assembly documents | [`docs/`](docs/) | Wiring, BOM, flashing, and assembly information |

The ZIP archives contain usable binaries or source snapshots. For continued development, extract the archives into dedicated project directories and maintain build instructions for each toolchain.

### Repository layout

```text
HoloSpin/
├── hardware/                 # Altium schematics, PCB, and manufacturing outputs
├── firmware/                 # MCU firmware and app/tool archives
│   └── HoloSpin-H743/        # STM32H743 source code
├── models/                   # STL files for 3D printing
├── docs/                     # BOM, assembly, flashing, and wiring documents
├── images/                   # Product photos, screenshots, and demonstration GIF
└── LICENSE
```

### Quick start

1. Read [`docs/BOM.md`](docs/BOM.md) and verify the required parts.
2. Assemble the PCB, wiring, and mechanical structure using [`docs/README.md`](docs/README.md).
3. Prepare firmware, the app, and the desktop tool using [`firmware/README.md`](firmware/README.md).
4. Reproduce the PCB with the Altium projects or manufacturing files in [`hardware/`](hardware/).
5. Print the parts in [`models/`](models/).

### System architecture

```text
PC slicing tool / Android app
          |
      Bluetooth serial
          |
STM32H743 <-> SD card (animation frame data)
          |
Hall sensor + LED driver array + brushless motor
```

- The STM32H743 reads frame data and controls scanning and rotational synchronization.
- The Hall sensor detects the rotation reference and corrects slice position.
- The SD card stores holographic animation files.
- Bluetooth carries commands from the mobile or desktop controller.
- The PC tool generates slices; the Android app provides device control.

### Installation and reproduction

**Hardware**

The hardware designs use Altium Designer formats. Open the `.PrjPcb` project in each relevant folder and use the `Project Outputs` directory as a manufacturing reference.

**Firmware**

The H743 project uses STM32 HAL, FatFS, and its CubeMX configuration. The `.ioc` file can regenerate the project in STM32CubeMX, or the prebuilt `.hex` file can be flashed directly.

**Software**

- Android: install `firmware/HoloSpin-HGC.apk`, or extract `HoloSpin-HGC.zip` for development.
- Desktop: extract `RuiJi.Slice-master.zip` and build or run it according to the archived project files.

> **Safety:** This is a high-speed rotating device. Secure the chassis and add an enclosure or guard during assembly and testing. Keep loose clothing and cables away from moving parts, and validate power, wiring, and motor speed at low RPM first.

### Demonstrations

- [YouTube Short 1](https://youtube.com/shorts/9DkobsICISs)
- [YouTube Short 2](https://youtube.com/shorts/NBvbbMMFv7Y)

### Documentation

- [Parts and BOM](docs/BOM.md)
- [Firmware and software](firmware/README.md)
- [Hardware directory](hardware/README.md)
- [Mechanical models](models/README.md)
- [Assembly documents](docs/README.md)

### License

Licensed under the [Apache License 2.0](LICENSE).

### Support

If this project helps you, support is welcome.

![WeChat QR code](docs/%E6%94%B6%E6%AC%BE%E7%A0%81.jpg)

[Donate with PayPal](https://www.paypal.com/ncp/payment/EKS3SACZ584BA)

### Acknowledgements

Thanks to everyone interested in open-source hardware and holographic displays.

# DIY kit

![DIY kit](images/3.png)
