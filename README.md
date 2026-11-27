# 基于 ESP32-C3 的 BLE 蓝牙 OTA 升级与网关系统

基于 **ESP32-C3 + ESP-IDF** 的 BLE ↔ UART 透传桥接固件。设备作为 BLE Peripheral 与手机 App 通信，同时通过 UART 与下游主控 MCU 交互，支持 **ESP32 自身 OTA 升级**、**下游 MCU 的 DFU 固件烧录**、**日志透传** 与 **远程 Shell**。

```mermaid
graph LR
    Phone[手机 App] <-->|BLE GATT| ESP[SkyBridge<br/>ESP32-C3]
    ESP <-->|UART1 115200| MCU[下游主控 MCU]
```

## 主要功能

- **双向透传**：手机 BLE 数据 ↔ 下游 MCU UART 数据，基于自定义帧协议与通道路由
- **OTA 升级**：ESP32 双分区（`ota_0`/`ota_1`）A/B 升级，按偏移分块请求，CRC16 包校验与失败重传，CRC32 整包校验
- **DFU 烧录**：将存放在 `fw_app` 分区的固件镜像烧录到下游 MCU
- **日志透传**：拦截 ESP 日志实时通过 BLE Notify 推送到手机
- **远程 Shell**：手机端通过 BLE 执行调试命令
- **模块化分层**：GATT Service 与业务 Profile 解耦，事件经 RunLoop 串行调度

## 硬件与配置

| 项目 | 配置 |
|------|------|
| 主控 | ESP32-C3（RISC-V，80 MHz） |
| 无线 | BLE 5.0（广播名 `SkyBridge`，Wi-Fi 未启用） |
| UART | `UART1`，115200 8N1，TX=GPIO4，RX=GPIO5 |
| Flash | 4 MB，自定义分区表 |

## 分区表（`partitions.csv`）

| 分区 | 类型 | 大小 | 用途 |
|------|------|------|------|
| `nvs` | data/nvs | 16 KB | 配置持久化 |
| `otadata` | data/ota | 8 KB | OTA 状态 |
| `phy_init` | data/phy | 4 KB | PHY 校准数据 |
| `ota_0` / `ota_1` | app/ota | 各 1536 KB | ESP32 双固件分区 |
| `fw_app` | 0x40/0x00 | 512 KB | 下游 MCU 固件镜像 |

## 目录结构

```
skybridge/
├── partitions.csv            # 分区表
├── sdkconfig.defaults        # 默认配置（esp32c3 / 4MB / BLE）
├── nvs_data_initial.csv      # NVS 初始数据
├── rebuild.sh                # 全量重建（build + gen_nvs + pack）
├── flash.sh                  # esptool 烧录脚本
├── pack.sh                   # 打包 Flash 下载工具
├── gen_nvs.sh                # 生成 NVS 初始镜像
└── main/
    ├── main.c                # app_main 启动编排
    ├── board.c               # 板级初始化（NVS）
    ├── runloop.c             # 事件循环调度器
    ├── commu/                # UART 驱动、帧协议、通道路由
    ├── bluetooth/            # BLE 控制器 / 协议栈 / GAP / GATT
    │   ├── service/          # CTRL / TRACE / OTA GATT 服务
    │   └── profile/          # 对应业务回调
    ├── dfu/                  # 下游 MCU 固件升级
    └── crc/                  # CRC16 / CRC32 校验
```

## GATT 服务

| 服务 | UUID | 功能 |
|------|------|------|
| CTRL | `0x3A10` | 版本读取、设备名、查找、杂项控制 |
| TRACE | `0x3A20` | 日志 Notify、远程 Shell |
| OTA | `0x3AF0` | 版本读取、升级数据、升级控制 |

## 快速开始

1. **克隆仓库**（含 `esp-idf` 子模块）：

   ```bash
   git clone --recursive https://github.com/yuyuyu-work/OTA.git
   cd OTA/skybridge
   ```

2. **构建**（需已安装 ESP-IDF，未设置 `IDF_PATH` 时脚本会自动 source 仓库内的 `esp-idf/export.sh`）：

   ```bash
   ./rebuild.sh     # fullclean + set-target esp32c3 + build + 生成 NVS + 打包
   ```

   或手动执行：

   ```bash
   idf.py set-target esp32c3
   idf.py build
   ```

3. **烧录**：

   ```bash
   ./flash.sh       # 视需要修改串口设备（默认 /dev/ttyACM0）
   # 或
   idf.py -p COMx flash monitor
   ```

> 脚本为 Bash 脚本，适用于 Linux / macOS / WSL；Windows 下可直接使用 `idf.py` 命令。
