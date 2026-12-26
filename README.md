# SmartMist · 四层主控板与控制逻辑

[![Controller](https://github.com/kgkjkjkk/smartmist-control/actions/workflows/test.yml/badge.svg)](https://github.com/kgkjkjkk/smartmist-control/actions/workflows/test.yml)

## V7.0 Rev A 设计摘要

依据 SmartMist V7.0 装配指南整理。70 × 60 mm 四层主控板集成 STM32F401RET6、3.3 V 稳压、复位和三路负载开关。传感器、LCD、蓝牙模块及负载在板外。指南记录了 ERC、DRC 和板图一致性检查，当前公开仓库尚未独立复核 CAD，也没有焊接、供电或运行结论。

```mermaid
flowchart TD
    L["水位和浊度"] -->|"PA0 / PA1"| MCU["STM32F401RET6"]
    H["DHT11"] -->|"PA8"| MCU
    MCU -->|"PB8 / PB9"| LCD["I²C 转换与 LCD"]
    MCU -->|"PA9 / PA10"| BT["蓝牙"]
    MCU --> OUT["三路开关"]
    OUT --> A["雾化模块"]
    OUT --> B["补水泵"]
    OUT --> C["排水泵"]
```

| 层 | 功能 |
| --- | --- |
| L1 | 顶层信号 |
| L2 | 地平面 |
| L3 | 分区电源 |
| L4 | 信号与铺地 |

| 主要器件 | 位号 | 型号 |
| --- | --- | --- |
| MCU | U1 | STM32F401RET6 |
| 稳压器 | U2 | AP2112K-3.3 |
| 负载开关与二极管 | Q1–Q3 / D1–D3 | AO3400A / SS14 |
| 输入保护 | Q4 / F1 / F2 | AO3401A / 1812L150 / 1812L050 |

这份选型摘要仅用于设计讨论，不能替代完整物料清单。调试记录见[验证表](bench.md)。

## 可运行的独立控制示例

Portable C controller for testing four modes with synthetic inputs. No physical output is driven.

[状态与输入](control.h) · [控制逻辑](control.c) · [测试台](test.c)

自动模式采用目标值上下各 2 个百分点的滞回带。手动模式读取开关，定时模式限制单次请求长度，远程模式要求在 5 秒内收到更新。缺水、水质判断异常、采样超时优先于四种工作模式。所有时间和阈值均为演示参数。

```sh
cc -std=c11 -Wall -Wextra -Werror control.c test.c -o sim
./sim
```

仅 MIST 表示请求雾化。集成时需消耗过期命令、锁存硬件故障，防止计时器整周回绕或故障解除后旧请求重新生效。当前示例不直接驱动负载。

## 硬件验证计划

| 环节 | 需保存的证据 |
| --- | --- |
| 一体化主控 PCB | 同版原理图、BOM、板框尺寸、叠层、ERC 与 DRC |
| 输入 | 温湿度、水位和浊度通道原始数据及标定记录 |
| 输出 | 先用假负载验证复位和故障时的输出，再记录断水、恢复与定时关闭波形 |

此仓库只发布独立控制示例，未包含 KiCad 原图、生产文件或实测数据。
