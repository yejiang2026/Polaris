<#
.SYNOPSIS
    在 docs/notes 下新建一篇带 front matter 的学习笔记。
.EXAMPLE
    .\scripts\new-note.ps1 "SPI 回环测试"
    .\scripts\new-note.ps1 -Title "SPI 回环测试" -Date 2026-12-22
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$Title,

    [Parameter()]
    [ValidatePattern('^\d{4}-\d{2}-\d{2}$')]
    [string]$Date = (Get-Date -Format 'yyyy-MM-dd')
)

$ErrorActionPreference = 'Stop'

$repoRoot = Split-Path -Parent $PSScriptRoot
$notesDir = Join-Path $repoRoot 'docs\notes'
if (-not (Test-Path -LiteralPath $notesDir)) {
    New-Item -ItemType Directory -Path $notesDir -Force | Out-Null
}

$safeTitle = ($Title.Trim() -replace '\s+', '-') -replace '[\\/:*?"<>|]', ''
if ([string]::IsNullOrWhiteSpace($safeTitle)) {
    throw '标题不能为空。'
}

$fileName = "$Date-$safeTitle.md"
$filePath = Join-Path $notesDir $fileName
if (Test-Path -LiteralPath $filePath) {
    throw "笔记已存在：$filePath"
}

$slug = ($safeTitle -replace '[^\p{L}\p{N}_-]', '-') -replace '-{2,}', '-'
$template = @'
---
title: "{{TITLE}}"
date: {{DATE}}
layout: default
permalink: /notes/{{DATE}}-{{SLUG}}/
---

# {{DATE}} · {{TITLE}}

- 阶段：
- 用时：
- 对应代码：

## 今天解决了什么问题
- 

## 用自己的话讲清原理
- 

## 踩坑记录
| 现象 | 原因 | 解决方案 |
| --- | --- | --- |
|  |  |  |

## 新收获 / 心得
- 

## 下一步
- [ ] 

## 参考
- 
'@

$text = $template.Replace('{{SLUG}}', $slug).Replace('{{DATE}}', $Date).Replace('{{TITLE}}', $Title.Trim())
$utf8NoBom = New-Object System.Text.UTF8Encoding($false)
[System.IO.File]::WriteAllText($filePath, $text, $utf8NoBom)

Write-Host "已创建笔记：$filePath"
Write-Host '记得在 README.md 的“最近笔记”里也加一条链接。'
