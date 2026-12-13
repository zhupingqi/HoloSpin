
# 硬件目录

本目录保存 HoloSpin 的 Altium Designer 原理图、PCB 工程和制造输出。

| 子目录 | 作用 |
|---|---|
| `3208led2层板/` | LED 显示屏及 2 层 PCB |
| `6432屏幕驱动板/` | 屏幕驱动板 |
| `H743转接板/` | STM32H743 主控转接板 |
| `屏幕连接板/` | 屏幕与主板连接板 |
| `电源及PWM控制板/` | 电源、PWM 与电机控制板 |

## 文件说明

- `.PrjPcb`：Altium 项目入口。
- `.SchDoc`：原理图源文件。
- `.PcbDoc`：PCB 源文件。
- `Project Outputs/`：Gerber、钻孔、DRC 和制造交付包。
- `__Previews/`：Altium 自动生成的预览文件。
- `History/`：Altium 历史或备份数据。
- `Project Logs/`：项目修改日志。

复刻时优先使用对应的 `.PrjPcb` 工程核对器件封装、原理图和布线；生产 PCB 时应以最新的 Gerber 制造包和装配说明为准，并在批量生产前完成可制造性检查。
