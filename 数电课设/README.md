[← 全部课程](../README.md) · [实验准备与验收清单](../实验指南/实验准备与验收清单.md) · [常见问题](../实验指南/常见问题.md)

# 数字电子技术课程设计

[课设报告与任务书（Word）](./数电课设实验报告.docx) · [全部 Quartus 工程包](./Quartus/)

报告有两个课题。先按题目选择工程，再对照报告中的模块设计和仿真波形。下面列出的是压缩包中可辨认的工程文件，尚未在开发板上逐一验证。

| 报告课题 | 推荐先看 | 解压后的工程入口 |
| --- | --- | --- |
| 第 1 章 · 数字频率计（第 1 页） | [taskone.rar](./Quartus/taskone.rar) | `taskone/taskone.qpf`，同目录有多个原理图文件（`.bdf`） |
| 第 2 章 · 电子秒表（第 7 页） | [tasktwo.rar](./Quartus/tasktwo.rar) | `tasktwo/top2.qpf` 和 `tasktwo/top2_1.qpf`，同目录有 Verilog 源码 |

秒表工程有两个版本。请分别检查顶层模块、时钟和按键引脚，再选择与实验板匹配的版本。文件名末尾的 `_1` 不能说明它是最终版。

## 另外两个压缩包

| 文件 | 可用于辨认的内容 |
| --- | --- |
| [test.rar](./Quartus/test.rar) | 有 `cezhou`、`counter`、`zhamengjishu` 等原理图文件，可对照测周和闸门计数相关模块。 |
| [test2.rar](./Quartus/test2.rar) | 工程文件嵌套在 `test2/project3/project3/`，可按 `xll1322_clock` 搜索。 |

这两个包与前两个工程的版本关系尚未确认。建议分别解压，保留各自的目录结构。
