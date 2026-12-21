# 01 · GPIO 点灯（STM32 标准外设库）

**目标**：用标准外设库（SPL）让 STM32F103C8T6 的板载 LED 间隔 500ms 闪烁，复习时钟使能、GPIO 初始化、BSRR/BRR 和 SysTick。

**硬件**：STM32F103C8T6 最小系统板（Blue Pill）  
**LED**：接在 PC13，低电平点亮（不同板子可能不同，以原理图为准）  
**现象**：LED 亮 0.5 秒 → 灭 0.5 秒，循环。

## 关键点

- 用外设前先开时钟：`RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);`
- PC13 配置为推挽输出：`GPIO_Mode_Out_PP`
- LED 低电平点亮：`GPIO_ResetBits(GPIOC, GPIO_Pin_13)` 亮，`GPIO_SetBits` 灭
- 延时用 SysTick：重装值 = `SystemCoreClock / 1000 - 1`，对应 1ms

## 怎么运行

这个目录只放一个 `main.c` 示例，不是一个完整工程。

1. 用你现在的标准库工程模板新建一个空白工程（或复制一个已能编译的 SPL 工程）。
2. 备份并替换工程里的 `User/main.c`（或你工程里放 `main.c` 的位置）为这里的 `main.c`。
3. 确认工程包含 `stm32f10x_gpio.c`、`stm32f10x_rcc.c`，并且有 `USE_STDPERIPH_DRIVER`、`STM32F10X_MD` 等宏定义。
4. 编译，用 ST-Link 下载，复位后观察 PC13 的 LED。

> 如果你的板子 LED 不在 PC13，改 `GPIO_Pin_x` 和对应的 GPIO 端口；注意有的板子是高电平点亮，把 `GPIO_ResetBits` / `GPIO_SetBits` 对调即可。

## 如果 LED 不亮，按顺序排查

1. 工程是否真的编译并下载成功（旧程序可能还在跑）。
2. 时钟是否使能（忘了 `RCC_APB2PeriphClockCmd`，所有 GPIO 寄存器写入都无效）。
3. LED 引脚是不是 PC13，板子的 LED 是不是低电平点亮。
4. `SystemCoreClock` 是否正确：如果系统时钟不是 72MHz，延时会按比例变化，但 LED 仍应亮灭。
5. 是否和工程里原有的 `SysTick` / `Delay` 初始化冲突：这个示例会独占 SysTick，其他延时函数暂时不要同时用。

## 自己改一改

- 改成亮 200ms、灭 800ms
- 改成按键控制 LED（下一个实验）
- 把 `led_init()` / 亮灭操作拆成 `led.c` / `led.h`，让 `main.c` 更干净
