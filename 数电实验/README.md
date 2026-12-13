[← 全部课程](../README.md) · [实验准备与验收清单](../实验指南/实验准备与验收清单.md) · [常见问题](../实验指南/常见问题.md)

# 数字电子技术实验

[实验报告（Word）](./数电实验.docx) · [全部 Quartus 工程包](./Quartus/)

报告包含 8 个实验，仓库只保留了其中部分工程。表中页码按报告正文标注，右栏按实验主题列出可参考的工程包。

| 实验 | 题目 | 起始页 | 相关工程 |
| --- | --- | ---: | --- |
| 1 | 数字逻辑芯片参数测试 | 1 | — |
| 2 | EDA 软硬件开发环境使用 | 7 | — |
| 3 | 组合逻辑电路分析与设计 | 11 | — |
| 4 | 时序逻辑电路分析与设计 | 21 | — |
| 5 | 脉冲整形电路应用 | 27 | — |
| 6 | FPGA 片上存储器应用 | 33 | [ROMsin.rar](./Quartus/ROMsin.rar) |
| 7 | ADC 应用 | 38 | [ADC.rar](./Quartus/ADC.rar) · [ADC1.rar](./Quartus/ADC1.rar) |
| 8 | DAC 应用 | 42 | [DAC.rar](./Quartus/DAC.rar) |

另有一个 [08_romAD_to_DA.rar](./Quartus/08_romAD_to_DA.rar)，解压后可从 `08_romAD_to_DA/AD.qpf` 打开，对照查看 AD 与 DA 相关设计。

## 两个 ADC 包怎么选

[ADC.rar](./Quartus/ADC.rar) 中有 `ADC/ADC.qpf`，[ADC1.rar](./Quartus/ADC1.rar) 中有 `ADC1/ADC.qpf`。两个工程的入口同名，请分开解压，避免覆盖。仅凭文件名无法判定哪个版本适合你的实验板。

建议在进实验室前先用 Quartus 打开工程，核对目标器件和引脚分配。如果个人电脑上的版本与实验室不同，保留原压缩包，在副本上尝试转换。
