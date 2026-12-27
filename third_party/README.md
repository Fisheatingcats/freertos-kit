# third_party/ (Read-Only External SDKs)

此目录只存放第三方开源库，**不要直接修改里面的源码**（`FreeRTOSConfig.h` 已分离到 `config/` 目录，`stm32h7rsxx_hal_conf.h` 已分离到 `boards/art_pi2/`）。

在网络畅通时运行根目录一键拉取脚本（Windows / Ubuntu 通用）：

```bash
python3 cmake/fetch_deps.py
```

脚本会自动拉取以下 4 个官方仓库：
- `FreeRTOS-Kernel` (`V11.1.0`)
- `cmsis-core` (`v5.6.0_cm7`)
- `cmsis-device-h7rs`
- `stm32h7rsxx-hal-driver`
