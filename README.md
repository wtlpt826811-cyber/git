# RoboMaster 校内赛电控考核

本仓库包含 RoboMaster 机甲大师校内赛电控考核的完整 STM32 工程，
按考核阶段分为「中期考核」与「初级小车」两部分。

## 工程列表

| 目录 | 阶段 | 说明 |
| --- | --- | --- |
| `jgb37_545_f401/` | 中期考核 | JGB37-545 减速电机 + PS2 遥控控制工程，含电机测试与 `hex/` 固件 |
| `servo_f401/` | 中期考核 | 舵机控制工程，含 PS2 遥控与扫掠测试固件 |
| `car_f427/` | 初级小车 | **四驱麦轮 + SG90 舵机 + PS2 手柄**，含技术文档与固件 |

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

提交的源码已去除个人注释：自写源文件全量剥离注释，
`Core/` 下仅清理 `USER CODE BEGIN/END` 区内的自写注释，CubeMX 框架注释与
ST 版权头保持原样。`car_f427` 去注释前后重新编译的 hex 字节完全一致。
