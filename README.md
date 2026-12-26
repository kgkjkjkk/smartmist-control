# SmartMist · 控制逻辑台架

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
