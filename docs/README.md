
# HoloSpin

一种基于旋转 LED 的 DIY 全息 3D 投影装置  
A DIY holographic 3D display based on rotating LEDs (Persistence of Vision)

![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)
![Status](https://img.shields.io/badge/status-open%20source-brightgreen)

## 项目简介

HoloSpin 是一套开源的旋转式全息 3D 显示方案。通过高速旋转的 LED 阵列，利用人眼视觉暂留效应，在空气中再现三维影像。

本项目包含：
- 完整硬件设计（原理图 / PCB）
- 固件源码（基于 STM32H743）
- 配套手机控制 APP
- 详细物料清单与组装文档

## 效果展示

https://youtube.com/shorts/9DkobsICISs?si=3pWz7Mw8PQuJoqw0

https://youtube.com/shorts/9DkobsICISs?si=58bZ67is_DbAr2Z-

https://youtube.com/shorts/NBvbbMMFv7Y?si=vaz2pHOAcwdI2C_Z

## 仓库结构

```text
HoloSpin/
├── docs/                 # 文档与物料清单
├── hardware/             # 硬件设计文件（PCB、原理图等）
├── firmware/             # 固件源码与相关文件
│   ├── HoloSpin-H743/    # 主控固件
│   ├── HoloSpin-HGC.apk  # 手机控制 APP
│   └── HoloSpin-HGC.zip
├── LICENSE
└── README.md
```

## 赞助与支持如果你觉得这个项目有帮助，欢迎支持：

![微信](https://github.com/zhupingqi/HoloSpin/blob/main/docs/%E6%94%B6%E6%AC%BE%E7%A0%81.jpg?raw=true)

https://www.paypal.com/ncp/payment/EKS3SACZ584BA

## 致谢

感谢所有对开源硬件和全息显示感兴趣的朋友。
