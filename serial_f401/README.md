# serial_f401 —— 串口通信（考核题目 2）

STM32F401CCU6 最小系统板 + USART1，与电脑串口助手通信。
CubeMX 工程名 `test_uart_block`（`.ioc` 与 Keil 工程沿用此名称）。

| 项目 | 内容 |
|---|---|
| MCU | STM32F401CCUx（Cortex-M4，84MHz，256KB Flash / 64KB RAM） |
| 串口 | USART1，`PA9 = TX`、`PA10 = RX` |
| 参数 | **115200 / 8 数据位 / 1 停止位 / 无校验 / 无流控** |
| 板载 LED | `PC13`（推挽输出，初始高电平 = 灭） |
| 固件 | `hex/test_uart_block.hex`（md5 `6d1d75dee21af5918f766139a4537065`） |

## 1. 实现的功能

**双向通信**：电脑下发 5 字节指令 → 单片机执行动作 → 单片机把收到的内容和运行状态
回传打印到串口助手。上电先主动打一行握手信息，之后每收到一帧就回一行。

上电输出：

```
UART ready: 115200 8N1, send 5 bytes
```

每收到 5 字节（`HAL_UART_Receive` 返回 `HAL_OK`）后回一行，例如上位机发 `c1234`：

```
RX:63 31 32 33 34 LED:1 N:1
```

| 字段 | 含义 |
|---|---|
| `RX:` | 本次收到的 5 个字节，**十六进制**逐字节展开（`'c'` = `0x63`） |
| `LED:` | 累计 LED 翻转次数 |
| `N:` | 累计成功接收帧数，用于确认链路没有丢帧 |

主循环：

```c
while (1)
{
  if (HAL_UART_Receive(&huart1, RxData, UART_RX_LEN, 1000U) == HAL_OK)
  {
    s_rxCount++;

    if (RxData[0] == 'c')
    {
      HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
      s_ledCount++;
    }

    /* 拼 "RX:xx xx xx xx xx LED:n N:m\r\n" 后 HAL_UART_Transmit 发出 */
    App_SendReply(TxData, len);

    RxData[0] = 0U;
  }
}
```

要点：

- `HAL_UART_Receive()` 阻塞等待，一次收 **5 字节**，超时 **1000ms**；
  只有返回 `HAL_OK` 才算收到完整一帧，超时就跳过、**不回包**，避免刷屏；
- 首字节为字符 `'c'` 时翻转 `PC13`，并把 `RxData[0]` 清零，防止同一帧被重复处理；
- 回包长度用 `len` 逐字节累加统计，没有用 `sprintf`/`printf`——
  AC5 下 `printf` 需要重定向 `fputc` 且会把整套格式化库链接进来（几 KB），
  这里两个手写函数 `App_AppendHex8()` / `App_AppendDec()` 只占几十字节；
- `TxData` 缓冲开 **48 字节**，最坏情况（两个计数器都到 `4294967295`）实测 47 字节，
  留 1 字节余量。

## 2. 测试方法

1. 用 USB-TTL 模块接串口：**TXD → PA10(RX)**、**RXD → PA9(TX)**、**GND → GND**
   （注意是交叉接：模块的 TX 接单片机的 RX）；
2. 电脑端打开串口助手，选对应 COM 口，参数设 **115200 / 8N1**，关闭流控；
3. 复位单片机，应立刻收到 `UART ready: 115200 8N1, send 5 bytes`；
4. 发送框输入 `cxxxx`（`c` 开头，共 5 个字符），点发送：
   - 收到 `RX:63 78 78 78 78 LED:1 N:1`；
   - 板载 LED 翻转一次（发一次亮、再发一次灭）；
5. 换成首字节不是 `c` 的帧（例如 `a1234`），会回 `RX:61 31 32 33 34 LED:1 N:2`——
   帧数 `N` 继续增加但 `LED` 不变，说明指令判定正常。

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

当前构建结果：**0 Error / 0 Warning**，
`Code = 5790 B，RO-data = 518 B，RW-data = 24 B，ZI-data = 1768 B`
（Flash 约 6.2KB / 256KB，RAM 约 1.8KB / 64KB）。

烧录方式：ST-Link 接 SWD，或用 STM32CubeProgrammer 下载 `hex/test_uart_block.hex`。

## 6. 说明

题目要求"实现单片机与电脑的通信，并输出调试信息"，
本工程两个方向都已实现：`HAL_UART_Receive()` 收指令、`HAL_UART_Transmit()` 回传状态。

回包内容刻意做成**十六进制原文 + 两个计数器**三部分：
- 原文展开能一眼看出上位机到底发了什么，字节错位/乱码时立刻能定位；
- `LED` / `N` 两个计数把"动作执行"和"帧接收"分开统计，
  演示时可以证明指令判定不是硬编码的偶发现象。

回包用 `HAL_UART_Transmit()` 轮询发送、超时 100ms，不占中断、不建 DMA，
指令帧只有 5 字节、回包几十字节，115200 下耗时不到 5ms，阻塞开销可以忽略。

提交前源码已按统一规则去注释：`Core/` 下仅清理
`/* USER CODE BEGIN */ .. /* USER CODE END */ 区内的自写注释，
其余为 CubeMX 生成的框架代码。
