# freertos-kit

一个**跨平台（Windows + Ubuntu）**、参考 Zephyr 思路设计的 **App / BSP / RTOS 解耦** 嵌入式固件框架。
首个支持板卡为 **RT-Thread ART-Pi 2 (`STM32H7R7L8H6`)**，并内置 **PC 原生仿真板 (`host_sim`)**，可在不插硬件的情况下直接在 Ubuntu / Windows 上验证同一套 `app/` 与 `middleware/` 代码。

## 目录架构与隔离铁律

```text
freertos-kit/
├── cmake/
│   ├── toolchains/arm-none-eabi-m7.cmake   # 跨平台 Cortex-M7 + fpv5-d16 工具链（无硬编码路径）
│   └── fetch_deps.py                       # 一键拉取 FreeRTOS-Kernel & STM32H7RS 官方 SDK
├── config/
│   └── FreeRTOSConfig.h                    # 内核配置与源码物理分离
├── third_party/                            # 只读第三方 SDK（不提交到业务仓库）
├── bsp/
│   └── include/                            # 【PUBLIC】硬件无关抽象接口 (bsp_board/led/uart/time.h)
├── boards/
│   ├── art_pi2/                            # 【PRIVATE】ART-Pi2 硬件层（HAL/CMSIS 不泄露给 app/）
│   └── host_sim/                           # PC 仿真板层（同一套 app/ 直接在电脑上跑）
├── middleware/                             # 纯 C 芯片无关组件（ringbuffer / 线程安全 fw_log）
├── app/                                    # 独立业务层（严禁 #include stm32 HAL 头文件！）
├── CMakeLists.txt
└── CMakePresets.json                       # Win PowerShell 与 Ubuntu Bash 完全一致的构建命令
```

> **编译器级解耦机制**：在 `boards/art_pi2/CMakeLists.txt` 中，STM32 HAL/CMSIS 头文件路径被设为 `PRIVATE`，仅将 `bsp/include/` 作为 `PUBLIC` 暴露给 `app/`。如果在 `app/` 中误写 `#include "stm32h7rsxx_hal.h"`，编译阶段会直接报错拦截。

---

## 快速上手（Windows & Ubuntu 完全一致）

### 1. 环境要求
在 Windows 或 Ubuntu 安装以下工具并加入 `PATH`：
- `arm-none-eabi-gcc`（ARM GNU Toolchain）
- `cmake` (>= 3.22) + `ninja`
- `git` + `python3`
- 烧录工具：`STM32CubeProgrammer`（提供 `STM32_Programmer_CLI`，原生支持 ART-Pi2 板载 ST-LINK 与后续外部 XSPI Flash）

### 2. 无需硬件，立刻在电脑上运行仿真验证（验证 App 解耦）
```bash
cmake --preset host-sim
cmake --build --preset host-sim
./build/host-sim/app/freertos-kit        # Windows: .\build\host-sim\app\freertos-kit.exe
```

### 3. 编译并烧录到 ART-Pi 2 (`STM32H7R7L8H6`)
第一步：拉取 FreeRTOS-Kernel 与 STM32H7RS 官方 HAL/CMSIS（联网时执行一次）：
```bash
python3 cmake/fetch_deps.py
```

第二步：编译（生成 `.elf` / `.bin` / `.hex` / `.map` 并打印 Flash/RAM 占用）：
```bash
cmake --preset art_pi2-debug
cmake --build --preset art_pi2-debug
```

第三步：用一根 Type-C 线连接 ART-Pi 2 的 ST-LINK 口，烧录到片内 64 KB Boot Flash (`0x08000000`)：
```bash
STM32_Programmer_CLI -c port=SWD -w build/art_pi2-debug/app/freertos-kit.bin 0x08000000 -v -rst
```
打开 ST-LINK 虚拟串口（115200 8N1），即可看到 `heartbeat` 与 `monitor` 任务日志输出！

---

## ART-Pi 2 硬件安全提示（重要！）

1. **阶段 1（默认）**：当前工程直接运行在片内 **64 KB Flash (`0x08000000`) + 448 KB AXI SRAM (`0x24000000`)**，无需配置外部 XSPI 下载算法，且默认开启 `BOARD_USE_SAFE_HSI_CLOCK = 1`（安全 64 MHz HSI 启动，不修改 `PWR_CR3` 的 LDO/SMPS 锁死位，零变砖风险）。
2. **开启 600 MHz PLL 前**：请先核对你的 ART-Pi 2 原理图或官方 SDK 确认电源模式（`PWR_LDO_SUPPLY` vs `PWR_DIRECT_SMPS_SUPPLY`），再将 `BOARD_USE_SAFE_HSI_CLOCK` 改为 `0`。
3. **阶段 2 演进**：练透 FreeRTOS 后，可将 `boards/art_pi2` 拆为 `boot`（片内 64 KB 初始化 XSPI XIP）+ `appli`（外部 64 MB Flash 跑完整 App），`app/` 层代码依然无需改动。

---

## 交接与进度记录

当前环境快照、已验证编译数据、避坑备忘与后续闯关路线见 [docs/HANDOVER.md](docs/HANDOVER.md)。
