# freertos-kit 项目技术交接文档（公开仓库版）

> **说明**：本文档仅记录**项目级技术架构、编译验证状态、硬件约束与工程路线**，不包含任何个人主机路径或隐私信息。  
> 个人开发机的本地路径、工具安装记录与私密备忘请写在 `docs/local/*.local.md`（已在 `.gitignore` 中忽略，绝不上传远程）。

---

## 1. 项目定位与当前状态

- **定位**：Windows + Ubuntu 跨平台、参考 Zephyr 思路实现 **App / BSP / RTOS 物理隔离** 的 FreeRTOS 固件底座。
- **已支持板卡**：
  - `boards/art_pi2`：RT-Thread ART-Pi 2（`STM32H7R7L8H6`，Cortex-M7 @ 600 MHz，64 KB 片内 Boot Flash + 620 KB SRAM）
  - `boards/host_sim`：PC 原生仿真板（Linux / Windows），用于脱离硬件验证同一套 `app/` 与 `middleware/` 代码
- **外部依赖（只读，不提交至本仓库）**：通过 `python3 cmake/fetch_deps.py` 拉取至 `third_party/`：
  - `FreeRTOS-Kernel` (`V11.1.0`)
  - `cmsis-core` (`v5.6.0_cm7`)
  - `cmsis-device-h7rs`
  - `stm32h7rsxx-hal-driver`

---

## 2. 已落地的核心架构设计

### 2.1 编译器级分层隔离
- `bsp/include/` 作为 `PUBLIC` 接口暴露纯 C 硬件抽象（`bsp_board.h` / `bsp_led.h` / `bsp_uart.h` / `bsp_time.h`）。
- `boards/art_pi2/CMakeLists.txt` 将 STM32H7RS HAL 与 CMSIS 头文件设为 `PRIVATE`，从编译期强制禁止 `app/` 直接引用 `#include "stm32h7rsxx_hal.h"`。
- `config/FreeRTOSConfig.h` 与 `third_party/FreeRTOS-Kernel` 物理分离，保持第三方源码只读干净。

### 2.2 已解决的关键底层工程问题
1. **静态库弱符号中断向量陷阱**：将 `startup_stm32h7r7xx.s` 与 `stm32h7rsxx_it.c` 拆为 CMake `OBJECT` 库（`bsp_board_vectors`），确保强符号 `HardFault_Handler` 等异常入口不会在 `.a` 静态库链接阶段被跳过而退化为 `Default_Handler`。
2. **HAL 时基与 FreeRTOS SysTick 隔离**：`HAL_InitTick()` 独立使用 `TIM6`（优先级 14），`SysTick`（优先级 15）与 `PendSV`（优先级 15）专供 FreeRTOS，避免共用 SysTick 引发抢占死锁。
3. **HardFault 现场提取**：`boards/art_pi2/stm32h7rsxx_it.c` 根据 `EXC_RETURN` bit 2 自动区分 `MSP`/`PSP`，提取崩溃栈帧（`R0-R3, R12, LR, PC, xPSR`）及 `CFSR/HFSR/BFAR` 至全局变量，便于调试器与 `.map` 精确定位。

### 2.3 已验证构建体积（GCC ARM 14.2.1）
| Preset | Flash (`text + data`) | RAM (`bss + data`) | 验证状态 |
| :--- | :--- | :--- | :--- |
| `host-sim` | PC 原生可执行文件 | - | 编译并运行通过 |
| `art_pi2-debug` | ~30.1 KB（占片内 64 KB Flash 47%） | ~77.2 KB（含 64 KB `heap_4`） | `.elf/.bin/.hex/.map` 生成通过 |
| `art_pi2-release` | ~19.4 KB（占片内 64 KB Flash 30%） | ~77.2 KB | `.elf/.bin/.hex/.map` 生成通过 |

经 `arm-none-eabi-nm` 核验，ELF 中 `SVC_Handler`、`PendSV_Handler`、`SysTick_Handler`、`TIM6_IRQHandler`、`HardFault_Handler`、`hardfault_c_handler` 均为强符号（`T`）。

---

## 3. ART-Pi 2 硬件关键约束与安全红线

1. **片内 Flash 仅 64 KB (`0x08000000`)**：
   - **Phase 1（当前）**：直接将最小 FreeRTOS + 分层 App 烧录至片内 64 KB Boot Flash 运行，无需外部 XSPI 下载算法。
   - **Phase 2（规划）**：拆分为 `boot`（片内 64 KB 初始化 XSPI）+ `appli`（外部 64 MB Flash XIP 执行）。
2. **⚠️ 电源模式锁死红线 (`PWR_CR3`)**：
   - `boards/art_pi2/board_config.h` 默认 `BOARD_USE_SAFE_HSI_CLOCK = 1`（安全 64 MHz HSI 启动，不触碰 `PWR_CR3` 的 LDO/SMPS 配置，零变砖风险）。
   - 开启 24 MHz HSE + 高频 PLL 前，**必须先核对对应板卡版本的原理图**，确认是 `PWR_LDO_SUPPLY` 还是 `PWR_DIRECT_SMPS_SUPPLY`（若误写锁死调试口，需拉高 `BOOT0` 并使用 STM32CubeProgrammer 全片擦除恢复）。
3. **板载基础外设映射（见 `boards/art_pi2/board_config.h`）**：
   - 红灯 `BSP_LED_RED`：`PO1`（高有效）
   - 蓝灯 `BSP_LED_BLUE`：`PO5`（低有效）
   - ST-LINK 虚拟串口：`UART4`（`PD1` TX / `PD0` RX，`GPIO_AF8_UART4`，`115200 8N1`）
4. **烧录工具说明**：较老版本的 `openocd`（如 `0.12.0`）尚未支持 STM32H7RS 系列，推荐使用官方 **STM32CubeProgrammer**（`STM32_Programmer_CLI`）或 **pyOCD + STM32H7RSxx_DFP**。

---

## 4. 工程演进路线 (Roadmap)

- [x] **M1：跨平台 CMake 骨架与分层验证**（Win/Linux Presets、`host-sim` 仿真、ART-Pi 2 片内 64 KB 固件编译通过）
- [ ] **M2：ART-Pi 2 实机点亮与串口验证**（蓝灯 500ms 闪烁 + `UART4` 监控日志）
- [ ] **M3：RTOS 同步与通信模块**（队列、二值信号量、互斥量与优先级反转演示）
- [ ] **M4：中断与底层诊断演练**（按键/串口中断 `FromISR` 延迟处理 + HardFault 注入与 `.map` 定位）
- [ ] **M5：Cortex-M7 进阶特性**（DMA + D-Cache 一致性实验、MPU 内存保护配置）
- [ ] **M6：Phase 2 双工程架构**（`boot` 片内 64 KB + `appli` 外部 XSPI Flash XIP + 串口 CLI）
- [ ] **M7：多板卡移植验证**（新增第二块 MCU 板卡目录，验证 `app/` 零修改跨芯片复用）
