# RoboMaster 校内赛电控中期考核

本仓库包含两个完整的 STM32F401 电控工程，来自 `ec_midterm_assessment.zip`。

## 工程列表

| 目录 | 说明 |
| --- | --- |
| `jgb37_545_f401/` | JGB37-545 减速电机 + PS2 遥控控制工程，含电机测试与 `hex/` 固件 |
| `servo_f401/` | 舵机控制工程，含 PS2 遥控与扫掠测试固件 |

## 开发环境

- MCU：STM32F401CCUx
- 配置工具：STM32CubeMX（`.ioc`、`.mxproject`）
- IDE：Keil MDK-ARM V5.32（`.uvprojx`、`.uvoptx`）
- 依赖：STM32F4 HAL 驱动与 CMSIS（源码及许可证已随工程附带）

## 打开方式

- 用 STM32CubeMX 打开对应目录下的 `.ioc` 文件可重新生成初始化代码；
- 用 Keil MDK-ARM 打开 `MDK-ARM/` 下的 `.uvprojx` 即可编译；
- `hex/` 目录保留了各功能版本的固件镜像。
