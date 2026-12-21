---
title: "Polaris · STM32 学习记录"
layout: default
---

# 🌟 Polaris · STM32 学习记录

> 记录 STM32 的学习过程、踩过的坑和亲手写的代码。

## 学习笔记

{% assign notes = site.pages | where_exp: "p", "p.path contains 'notes/'" | sort: "date" | reverse %}
{% for note in notes %}
- {{ note.date | date: "%Y-%m-%d" }} · [{{ note.title | default: note.name }}]({{ note.url | relative_url }})
{% else %}
- 还没有笔记。
{% endfor %}

## 仓库入口

- [GitHub 仓库首页](https://github.com/yejiang2026/Polaris)
- [学习路线与进度](https://github.com/yejiang2026/Polaris/blob/main/docs/学习路线与进度.md)
- [代码目录](https://github.com/yejiang2026/Polaris/tree/main/code)
