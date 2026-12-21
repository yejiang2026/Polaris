# code · 代码目录

每个实验 / 项目占一个编号目录：

```text
code/
├── 01-gpio-led/          标准库点灯示例
├── 02-usart-printf/      （待添加）串口 printf
├── 03-i2c-oled/          （待添加）OLED 显示
└── ...
```

## 每个实验目录至少包含

- `README.md`
  - 目标：这个实验要验证什么
  - 硬件与接线：板子型号、引脚、外设
  - 关键配置：时钟、GPIO 模式、波特率等
  - 现象：下载后应该看到什么
  - 踩坑：遇到了什么问题、怎么解决的
- 源码：`.c` / `.h` / 启动文件 / 链接脚本，或者完整的 Keil/CubeIDE 工程

## 不要提交的东西

`build/`、`Objects/`、`Listings/`、`Debug/`、`*.o`、`*.axf`、`*.hex`、`*.bin` 等编译产物已经在 `.gitignore` 中。  
想分享可烧录的固件时，把它作为附件发到 GitHub Release 里，仓库中只保留源码和工程文件。

## 已有示例

- [01-gpio-led](01-gpio-led/)：用标准外设库让 PC13 板载 LED 闪烁，并说明 SysTick 延时和工程接入方式。
