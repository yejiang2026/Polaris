---
title: "Git 速查"
layout: default
permalink: /git/
---

# Git 速查（Windows / PowerShell）

## 第一次使用前

```powershell
git config --global user.name "你的名字"
git config --global user.email "你的邮箱"
git config --global core.quotepath false   # 让中文文件名正常显示
git config --global init.defaultBranch main
```

## 每天的流程

```powershell
# 1. 第一次：把仓库拉到本地
git clone https://github.com/yejiang2026/Polaris.git
cd Polaris

# 2. 每次开始前先同步
git pull

# 3. 写笔记 / 写代码，然后看看改了哪些文件
git status

# 4. 提交
git add .
git commit -m "docs: 添加 SPI 回环测试笔记"

# 5. 上传到 GitHub
git push
```

提交信息常用前缀：

| 前缀 | 用在什么地方 | 例子 |
| --- | --- | --- |
| `docs:` | 笔记、README、路线 | `docs: 添加 SPI 回环测试笔记` |
| `code:` | 新实验、新功能 | `code: 完成 GPIO 按键消抖实验` |
| `fix:` | 修 bug | `fix: 修正 SysTick 重装值计算` |
| `chore:` | 整理目录、脚本、配置 | `chore: 更新 .gitignore` |

## 文件必须有正确的扩展名

| 内容 | 扩展名 | 例子 |
| --- | --- | --- |
| 学习笔记 | `.md` | `2026-12-21-开始记录STM32学习.md` |
| C 源码 / 头文件 | `.c` / `.h` | `main.c`、`oled.h` |
| 汇编启动文件 | `.s` | `startup_stm32f103c8.s` |
| 链接脚本 | `.ld` | `STM32F103C8_flash.ld` |
| Keil 工程 | `.uvprojx` | `Project.uvprojx` |
| CubeMX 配置 | `.ioc` | `blink.ioc` |

> 在 GitHub 网页上点“Add file”时，文件名要连同扩展名一起写，例如 `2026-12-21-SPI.md`；  
> 只写 `stm32学习` 会变成没有扩展名的普通文件，GitHub 也不会把它按 Markdown 渲染。

## 常见操作

```powershell
# 看看某个文件改了什么
git diff

# 撤销还没 add 的修改（注意：修改会丢）
git restore 文件名

# 把文件从暂存区拿回来，保留修改
git restore --staged 文件名

# 修改最近一次提交的说明
git commit --amend -m "新的提交说明"

# 查看历史
git log --oneline --graph --all

# 放弃最近一次提交，但保留修改内容
git reset --soft HEAD~1
```

## 新实验怎么放

```powershell
# 示例：新建一个串口实验目录
New-Item -ItemType Directory -Path code\02-usart-printf -Force
# 放好源码和 README 后
git add code\02-usart-printf
git commit -m "code: 添加 USART printf 实验"
git push
```

## 不想敲命令

可以安装 [GitHub Desktop](https://desktop.github.com/)：Clone 仓库 → 改文件 → 写提交信息 → Commit → Push。理解上面几条命令后，用图形界面会更省事。

## 参考资料

- [Git 官方文档](https://git-scm.com/doc)
- [GitHub 中文文档](https://docs.github.com/zh)
