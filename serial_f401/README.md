# serial_f401 —— 串口通信（考核题目 2）

STM32F401CCU6 最小系统板 + USART1，与电脑串口助手通信。
CubeMX 工程名 `test_uart_block`（`.ioc` 与 Keil 工程沿用此名称）。

| 项目 | 内容 |
|---|---|
| MCU | STM32F401CCUx（Cortex-M4，84MHz，256KB Flash / 64KB RAM） |
| 串口 | USART1，`PA9 = TX`、`PA10 = RX` |
| 参数 | **115200 / 8 数据位 / 1 停止位 / 无校验 / 无流控** |
| 板载 LED | `PC13`（推挽输出，初始高电平 = 灭） |
| 固件 | `hex/test_uart_block.hex`（md5 `c8aed428058c6222ae89d30c8fb827e4`） |

## 1. 实现的功能

单片机通过 USART1 从电脑接收数据，收到指定字符后控制板载 LED：

```c
while (1)
{
    HAL_UART_Receive(&huart1, RxData, 5, 1000);
    if (RxData[0] == 'c')
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        RxData[0] = 0;
    }
}
```

- `HAL_UART_Receive()` 阻塞等待，一次收 **5 字节**，超时 **1000ms**；
- 收到后检查首字节是否为字符 `'c'`，是则翻转 `PC13`，然后把 `RxData[0]` 清零，
  避免同一帧被重复处理；
- 超时未收满 5 字节时函数返回超时错误，循环继续等待下一帧。

## 2. 测试方法

1. 用 USB-TTL 模块接串口：**TXD → PA10(RX)**、**RXD → PA9(TX)**、**GND → GND**
   （注意是交叉接：模块的 TX 接单片机的 RX）；
2. 电脑端打开串口助手，选对应 COM 口，参数设 **115200 / 8N1**，关闭流控；
3. 发送框输入 `cxxxx`（`c` 开头，共 5 个字符），点发送；
4. 单片机每收到一次首字符为 `c` 的 5 字节数据，板载 LED 翻转一次——
   发一次亮、再发一次灭。

## 3. 引脚分配

| 功能 | 引脚 | 模式 |
|---|---|---|
| USART1_TX | PA9 | 复用推挽（AF7） |
| USART1_RX | PA10 | 复用推挽（AF7） |
| LED | PC13 | 推挽输出，初始高电平 |

## 4. 时钟配置

板载 **25MHz** 晶振（WeAct F401CCU6 的标配）：HSE 25MHz → PLL（M=12, N=96, P=4）
→ **SYSCLK = 50MHz**，AHB = 50MHz，APB1 = 25MHz，APB2 = 50MHz，
`FLASH_LATENCY_1`，电压调节 `PWR_REGULATOR_VOLTAGE_SCALE2`。

> 注意这个工程的主频是 50MHz，和 `car_f427/`（180MHz）不同，两者的
> `SystemClock_Config()` 不能互抄——波特率寄存器由 HAL 按 `HAL_RCC_GetPCLK2Freq()`
> 自动计算，主频改了但时钟树配错会导致实际波特率偏差、串口乱码。
>
> USART1 挂在 APB2（50MHz），115200 波特率下 `BRR ≈ 434`，
> 实际约 115207，误差 +0.006%，在容限内。

## 5. 编译与烧录

```bash
# Keil 命令行（-b 全量重建）
"C:/Users/36877/AppData/Local/Keil_v5/UV4/UV4.exe" -b test_uart_block.uvprojx -j0 -o build.log
```

当前构建结果：**0 Error / 0 Warning**

烧录方式：ST-Link 接 SWD，或用 STM32CubeProgrammer 下载 `hex/test_uart_block.hex`。

## 6. 说明

本工程只实现了**电脑 → 单片机**方向（接收指令并执行动作）。
若需要单片机主动向电脑输出调试信息（题目原话中的"输出调试信息"），
需要补一段 `HAL_UART_Transmit()`，例如上电打印版本号、每次收到指令后回显
当前 LED 状态——TXRX 已配成 `UART_MODE_TX_RX`，硬件上双向通路是通的，
只差发送侧代码。

提交前源码已按统一规则去注释：`Core/` 下仅清理
`/* USER CODE BEGIN */ .. /* USER CODE END */ 区内的自写注释，
其余为 CubeMX 生成的框架代码。
