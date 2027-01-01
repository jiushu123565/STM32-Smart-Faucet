# STM32-Smart-Faucet

基于 STM32F103C8T6 和 HAL 的红外感应水龙头原型。手伸到感应区时水泵启动，手移开后停泵。当前版本只实现感应启停和 LED 指示。

An infrared faucet prototype built with STM32 HAL. The sensor controls a pump and a status LED.

## 实测与引脚

| 感应区 | PA9 红外输入 | PA5 水泵控制 | PA11 指示灯 |
| --- | --- | --- | --- |
| 有遮挡 | 低电平 | 高电平，出水 | 低电平，常亮 |
| 无遮挡 | 高电平 | 低电平，停泵 | 每 500 ms 翻转一次 |

PA9 配置为上拉输入。红外模块 OUT 在遮挡时实测约 0.15 V，无遮挡时约 5 V。复现时先核对输入引脚允许的电压范围，必要时使用电平转换。PA5 只接驱动电路的控制端，5 V 水泵由驱动电路供电。

## 导入工程

1. 下载并解压仓库。在 STM32CubeIDE 中选择 **File → Import → General → Existing Projects into Workspace**。
2. 选择包含 `.project` 和 [waterpot.ioc](waterpot.ioc) 的目录，勾选 **waterpot** 并完成导入。若工作区已有同名工程，可用新工作区打开。
3. 选择 **Debug** 配置，执行 **Project → Build Project**。工程包含 HAL、CMSIS、启动文件和链接脚本，无需先重新生成代码。
4. 核对接线后用 ST-LINK 下载程序。先观察 LED 状态，再让水泵进水口浸入水中，反复伸手、移开，检查出水和停泵是否对应上表。

## 代码导读

- [main.c](Core/Src/main.c) 初始化 GPIO，在主循环中根据红外状态控制水泵和指示灯。
- [Infrared.c](Core/Hardware/Infrared.c) 将 PA9 的低电平转换为检测结果 1。
- [pump.c](Core/Src/pump.c) 封装 PA5 的启停操作。
- [led.c](Core/Hardware/led.c) 使用 HAL_GetTick 实现非阻塞闪烁。

**当前限制**　主循环已经计算 30 ms 稳定状态 `stable_state`，实际控制分支仍直接调用 `Infrared_State()`。因此短暂的信号变化仍可能触发启停。当前版本未实现 PWM 调速、语音控制或水位监测。

## 调试记录

首次试水时水泵通电却没有出水。当时进水口和出水口都接了软管。取下进水端的软管，让进水口直接浸入水中，只保留出水管后，水泵恢复出水。

## 工程说明

该版本基于已完成出水测试的工程整理，补齐了红外和 LED 函数声明，保留原有控制逻辑。工程配置记录的固件包为 STM32Cube FW_F1 V1.8.7。第三方组件的许可文件见 [CMSIS](Drivers/CMSIS/LICENSE.txt)、[STM32F1 设备支持](Drivers/CMSIS/Device/ST/STM32F1xx/License.md) 和 [HAL](Drivers/STM32F1xx_HAL_Driver/LICENSE.md)。
