
# HoloSpin
> 一种基于旋转 LED 与视觉暂留的开源全息 3D 投影装置

![MCU](https://img.shields.io/badge/MCU-STM32H743-blue)
![PCB](https://img.shields.io/badge/PCB-已开源-green)
![APP](https://img.shields.io/badge/APP-Android-lightgrey)
![PC](https://img.shields.io/badge/PC-C%23%20%2F%20.NET-512BD4?logo=dotnet&logoColor=white)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

![HoloSpin 运行效果](../images/01.gif)

## 项目简介

HoloSpin 是一套开源的旋转式全息 3D 显示方案。通过高速旋转的 LED 阵列，利用人眼视觉暂留效应，在空气中再现三维影像。

本项目包含：
- 完整硬件设计（原理图 / PCB）
- 固件源码（基于 STM32H743）
- 配套手机控制 APP
- 详细物料清单与组装文档
- STL 3D打印文件

## 效果展示

https://youtube.com/shorts/9DkobsICISs?si=3pWz7Mw8PQuJoqw0

https://youtube.com/shorts/9DkobsICISs?si=58bZ67is_DbAr2Z-

https://youtube.com/shorts/NBvbbMMFv7Y?si=vaz2pHOAcwdI2C_Z

## 零件列表

![HoloSpin 零件列表](../images/11.jpg)

## 最终效果

![HoloSpin 最终效果](../images/1.jpg)

## 仓库结构

```text
HoloSpin/
├── docs/                 # 文档与物料清单
├── hardware/             # 硬件设计文件（PCB、原理图等）
├── firmware/             # 固件源码与相关文件
│   ├── HoloSpin-H743/    # 主控固件
│   ├── HoloSpin-HGC.apk  # 手机控制 APP
│   └── HoloSpin-HGC.zip
├── STL                   # 3D打印文件
├── LICENSE
└── README.md
```

## 欢迎支持：

如果你觉得这个项目对你有帮助

![微信](https://github.com/zhupingqi/HoloSpin/blob/main/docs/%E6%94%B6%E6%AC%BE%E7%A0%81.jpg?raw=true)

https://www.paypal.com/ncp/payment/EKS3SACZ584BA

## 致谢

感谢所有对开源硬件和全息显示感兴趣的朋友。
