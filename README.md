# RoboMaster 校内赛电控考核

本仓库包含 RoboMaster 机甲大师校内赛电控考核的完整 STM32 工程，
按考核阶段分为「中期考核」与「初级小车」两部分。

## 工程列表

| 目录 | 阶段 | 说明 |
| --- | --- | --- |
| `jgb37_545_f401/` | 中期考核 | JGB37-545 减速电机 + PS2 遥控控制工程，含电机测试与 `hex/` 固件 |
| `servo_f401/` | 中期考核 | 舵机控制工程，含 PS2 遥控与扫掠测试固件 |
| `car_f427/` | 初级小车 | **四驱麦轮 + SG90 舵机 + PS2 手柄**，含技术文档与固件 |
| `serial_f401/` | 初级小车 | 串口通信（USART1），考核题目 2 |

## 初级小车（`car_f427/`）

| 项目 | 内容 |
| --- | --- |
| 主控 | PICK-02 / STM32F427IIT6，180MHz |
| 底盘 | PICK-DRV4 + Chassis_4WD_555，4× JGB37-545 麦克纳姆轮 |
| 舵机 | SG90，TIM12_CH2（`J_SV6`），50Hz |
| 遥控 | PS2 无线手柄 + 接收器 |
| 固件 | `car_f427/hex/car_f427.hex` |

功能：左摇杆上下 = 前进 / 后退（速度与行程线性成比例）、左摇杆左右 = 横移、
右摇杆左右 = 转向、L1 / L2 = 舵机正转 / 反转（按住移动、松手停）。

考核题目对应关系（详见 [`car_f427/技术文档.md`](car_f427/技术文档.md)）：

| 题 | 考核内容 | 实现位置 |
| --- | --- | --- |
| 1 | 遥控器对频及协议解包 | `User/ps2.c` |
| 3 | 云台动力设备角度控制 | `User/Servo.c` |
| 4 | 底盘动力设备速度控制 | `User/Motor.c`、`User/Chassis.c` |
| 5 | 远程控制角度 / 速度（遥控小车） | `main.c`、`User/Chassis.c` |
| 6 | Git 代码管理 | 本仓库 |

接线与上电流程见 [`car_f427/README.md`](car_f427/README.md)。

## 串口通信（`serial_f401/`）

| 项目 | 内容 |
| --- | --- |
| 考核题目 | 2 —— 通过串口实现单片机与电脑的通信，并输出调试信息（3 分） |
| 主控 | STM32F401CCU6 核心板，SYSCLK 50MHz（HSE 25MHz） |
| 串口 | USART1，PA9 = TX / PA10 = RX，115200 8N1 |
| 板载 LED | PC13 |
| 固件 | `serial_f401/hex/test_uart_block.hex`（md5 `6d1d75dee21af5918f766139a4537065`） |

功能：**双向通信**。上电主动打印握手行；之后每次收到上位机 5 字节数据，
首字节为 `'c'` 时翻转 PC13，并把收到的字节以十六进制连同两个计数器回传：

```
UART ready: 115200 8N1, send 5 bytes        <- 上电握手
RX:63 31 32 33 34 LED:1 N:1                 <- 发 c1234 后的回包
```

`RX` 是本次收到的 5 个字节（`'c'` = `0x63`），`LED` 是累计翻转次数，
`N` 是累计接收帧数。收发都走轮询 `HAL_UART_Receive/Transmit`，不占中断、不建 DMA。

测试方法：USB-TTL 模块与板子**交叉连接**（模块 TXD → PA10、模块 RXD → PA9、GND 共地），
串口助手按 115200 8N1 发送 5 字节 `cxxxx`，应收到对应的 `RX:` 回包并看到 PC13 翻转。
详细说明见 [`serial_f401/README.md`](serial_f401/README.md)。

## 开发环境

- 中期考核：STM32F401CCUx
- 初级小车：STM32F427IITx
- 配置工具：STM32CubeMX（`.ioc`、`.mxproject`）
- IDE：Keil MDK-ARM V5（`.uvprojx`、`.uvoptx`），AC5 编译器
- 依赖：STM32F4 HAL 驱动与 CMSIS（源码及许可证已随工程附带）

## 打开方式

- 用 STM32CubeMX 打开对应目录下的 `.ioc` 文件可重新生成初始化代码；
- 用 Keil MDK-ARM 打开 `MDK-ARM/` 下的 `.uvprojx` 即可编译；
- `hex/` 目录保留了各功能版本的固件镜像。

## 源码说明

提交的源码已去除个人注释，口径分三层：

- `User/` 等自写源文件：全量剥离注释；
- `Core/` 下 CubeMX 生成的文件：仅清理 `USER CODE BEGIN/END` 区内的自写注释，
  其中的 ST 文件头版权块因位于 `USER CODE BEGIN Header` 区内会被一并剔除；
- `Drivers/` 下的 HAL 驱动与 CMSIS：未做改动，ST 版权头与许可声明原样保留。

`car_f427` 与 `serial_f401` 去注释后均重新编译验证，结果都是 `0 Error / 0 Warning`（AC5）：

- `car_f427`：hex 与去注释前**字节完全一致**（md5 `7b60955ef6f097e61ede662d71b4eb8b`），
  可以确认删掉的只有注释文本、没有动逻辑；
- `serial_f401`：去注释后同样字节一致；其后在此基础上补了串口回传功能，
  现在的固件 md5 是 `6d1d75dee21af5918f766139a4537065`，与原始版本不同是功能变更所致。
