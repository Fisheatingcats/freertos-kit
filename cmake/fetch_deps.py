#!/usr/bin/env python3
"""
Cross-platform dependency fetcher for freertos-kit (Windows & Ubuntu).
Clones read-only third-party SDKs into third_party/ with shallow depth.

Usage:
    python3 cmake/fetch_deps.py
"""

import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
THIRD_PARTY = ROOT / "third_party"

DEPS = [
    (
        "FreeRTOS-Kernel",
        "https://github.com/FreeRTOS/FreeRTOS-Kernel.git",
        "V11.1.0",
    ),
    (
        "cmsis-core",
        "https://github.com/STMicroelectronics/cmsis-core.git",
        "v5.6.0_cm7",
    ),
    (
        "cmsis-device-h7rs",
        "https://github.com/STMicroelectronics/cmsis-device-h7rs.git",
        None,  # default branch (latest official release)
    ),
    (
        "stm32h7rsxx-hal-driver",
        "https://github.com/STMicroelectronics/stm32h7rsxx-hal-driver.git",
        None,
    ),
]


def run(cmd: list[str]) -> None:
    print(f"[fetch] Running: {' '.join(cmd)}")
    subprocess.run(cmd, check=True)


def main() -> int:
    THIRD_PARTY.mkdir(parents=True, exist_ok=True)
    for name, url, tag in DEPS:
        dest = THIRD_PARTY / name
        if dest.exists() and any(dest.iterdir()):
            print(f"[fetch] Skip {name} (already exists at {dest})")
            continue
        cmd = ["git", "clone", "--depth", "1"]
        if tag:
            cmd += ["--branch", tag]
        cmd += [url, str(dest)]
        try:
            run(cmd)
        except subprocess.CalledProcessError as exc:
            print(f"[error] Failed to clone {name}: {exc}", file=sys.stderr)
            print(
                "[hint] Check network/proxy settings (e.g. git config --global --get http.proxy).",
                file=sys.stderr,
            )
            return 1
    print("\n[fetch] All third-party SDKs are ready!")
    print("[next]  Run: cmake --preset art_pi2-debug && cmake --build --preset art_pi2-debug")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
