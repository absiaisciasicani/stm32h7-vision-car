# stm32h7-vision-car

基于 **STM32H7 + OV2640** 的视觉循迹智能小车工程，集成摄像头驱动、图像二值化、赛道边界扫描、赛道元素识别及 LCD 显示驱动，适用于嵌入式机器视觉与智能小车循迹算法的学习、调试和二次开发。

工程采用 C 语言开发，使用 STM32CubeMX 管理芯片及外设配置，提供 Keil MDK 工程文件。

## 目录

- [功能特性](#功能特性)
- [目录结构](#目录结构)
- [环境与依赖](#环境与依赖)
- [快速上手](#快速上手)
- [图像处理与参数配置](#图像处理与参数配置)
- [常见问题](#常见问题)
- [开源协议](#开源协议)

## 功能特性

| 功能模块 | 主要内容 |
| --- | --- |
| 摄像头驱动 | OV2640 配置、SCCB 通信及 DCMI 图像采集相关驱动 |
| 图像处理 | 灰度图像处理、基于大津法（Otsu）的阈值计算、图像二值化及曝光调整接口 |
| 赛道扫描 | 逐行扫描跳变沿，记录左右边界、补线位置及丢线状态 |
| 元素识别 | 包含直道、左转、右转等赛道类型定义，以及斑马线和丢线统计相关数据结构 |
| LCD 显示 | SPI LCD 驱动、字库及图像显示相关资源 |
| 外设配置 | DCMI、DMA、GPIO、I2C、SPI、TIM、USART 等外设初始化代码 |

> 本仓库主要包含视觉采集与赛道图像处理相关代码。整车运行所需的电机驱动、转向控制及闭环控制功能需结合实际硬件和应用代码确认。

## 目录结构

```text
stm32h7-vision-car/
├── Base/
│   └── type_def.h                # 公共数据类型定义
├── Core/
│   ├── Inc/                      # 主程序、外设及 HAL 配置头文件
│   └── Src/                      # 主程序、外设初始化、中断及系统配置
├── HardWare/
│   ├── LCD/                      # SPI LCD 驱动、字库及图像资源
│   └── OV2640/                   # 摄像头驱动、寄存器配置及 SCCB 通信
├── camera_process/
│   ├── Binarization.c            # 图像二值化相关实现
│   ├── Binarization.h            # 图像缓冲区及处理接口声明
│   ├── scan_line.c               # 赛道扫描相关实现
│   ├── scan_line.h               # 扫描参数及行信息结构体
│   ├── Element_recognition.c     # 赛道元素识别相关实现
│   └── Element_recognition.h     # 赛道信息结构体及类型定义
├── MDK-ARM/
│   └── car.uvprojx               # Keil MDK 工程文件
├── car.ioc                       # STM32CubeMX 工程配置
├── .gitignore                    # Git 忽略规则
├── LICENSE                       # MIT 开源协议
└── README.md                     # 项目使用指南
```

## 环境与依赖

### 硬件准备

| 硬件 | 说明 |
| --- | --- |
| STM32H7 主控板 | 具体芯片型号、封装及时钟配置以 `car.ioc` 为准 |
| OV2640 摄像头模块 | 用于图像采集，需与主控板的摄像头接口及电气规格匹配 |
| SPI LCD 显示模块 | 用于显示调试，需与 `HardWare/LCD/` 中的驱动兼容 |
| 调试下载器 | 可使用支持目标芯片的 ST-LINK 等调试器 |

接线前请在 STM32CubeMX 中打开 `car.ioc`，核对 DCMI 数据线、同步信号、摄像头时钟以及 SPI 等引脚分配。同时检查摄像头 SCCB 和 LCD 控制引脚在驱动代码中的定义。

### 软件准备

| 软件或组件 | 用途 |
| --- | --- |
| [STM32CubeMX](https://www.st.com/en/development-tools/stm32cubemx.html) | 查看外设配置、重新生成工程及官方驱动代码 |
| [STM32CubeH7](https://www.st.com/en/embedded-software/stm32cubeh7.html) | 提供 STM32H7 系列 HAL、CMSIS 等官方依赖 |
| [Keil MDK](https://www.keil.com/mdk5/) | 打开工程、编译、下载及在线调试 |
| STM32H7 Device Family Pack | 为 Keil MDK 提供目标器件支持 |

建议使用与 `car.ioc` 及 `MDK-ARM/car.uvprojx` 兼容的软件、固件包和编译器版本。具体版本请通过工程配置确认，避免因直接升级导致生成代码或编译选项发生变化。

### 依赖说明

为减小仓库体积，仓库未包含完整的 HAL、CMSIS 等官方驱动库，也未包含 `.hex`、`.axf`、`.o` 等编译产物。

首次使用时，请通过 `car.ioc` 重新生成所需的官方依赖及启动文件。若本地已有兼容的依赖文件，且工程中的引用路径有效，也可以直接打开 Keil 工程进行编译。

## 快速上手

### 1. 获取工程

通过 GitHub 页面选择 **Code → Download ZIP** 下载并解压源码，或使用 Git 克隆仓库。

```bash
git clone <仓库地址>
cd stm32h7-vision-car
```

请将 `<仓库地址>` 替换为当前仓库的实际 Git 地址。

### 2. 使用 STM32CubeMX 恢复依赖

1. 启动 STM32CubeMX，打开根目录下的 [`car.ioc`](car.ioc)。
2. 根据工程提示安装对应版本的 STM32CubeH7 固件包。
3. 在 **Pinout & Configuration** 和 **Clock Configuration** 中检查芯片、引脚及系统时钟配置。
4. 在 **Project Manager** 中检查工程名称、生成位置及工具链，确保工具链设置为 **MDK-ARM**。
5. 在 **Code Generator** 中选择将所需的库文件复制到工程目录，并启用保留用户代码的选项。
6. 单击 **GENERATE CODE** 生成代码。
7. 检查生成的 `Drivers/` 目录、启动文件及 Keil 工程中的依赖引用是否完整。

> **注意：** 重新生成代码可能修改 `Core/` 下的源文件及 `MDK-ARM/car.uvprojx`。建议提前提交或备份现有修改，生成后检查文件差异，尤其注意 `USER CODE BEGIN` 和 `USER CODE END` 标记区域之外的自定义代码。

### 3. 打开并检查 Keil 工程

使用 Keil µVision 打开 [`MDK-ARM/car.uvprojx`](MDK-ARM/car.uvprojx)。

首次打开时，请检查以下配置。

- 在 **Pack Installer** 中安装目标芯片对应的 STM32H7 器件支持包。
- 在 **Options for Target → Device** 中核对目标芯片型号。
- 在 **Options for Target → Target** 中确认所选编译器已安装。
- 在工程文件列表中确认摄像头、LCD、图像处理及官方驱动源文件均已正确加入。
- 在 **Options for Target → C/C++ → Include Paths** 中检查头文件搜索路径。

若重新生成后自定义头文件路径丢失，可参考以下相对于 `MDK-ARM/` 的路径进行补充。

```text
../Core/Inc
../Base
../HardWare/LCD
../HardWare/OV2640
../camera_process
```

HAL 和 CMSIS 的头文件路径应与 STM32CubeMX 实际生成的目录一致。

### 4. 编译工程

在 Keil µVision 中选择 **Project → Rebuild all target files**，执行完整编译。

检查 **Build Output**，确认编译及链接过程没有错误，并检查相关警告。若需生成 HEX 文件，可在 **Options for Target → Output** 中勾选 **Create HEX File** 后重新编译。

### 5. 下载与运行

1. 断电连接主控板、OV2640 摄像头及所需的显示模块，核对供电电压和引脚连接。
2. 连接调试下载器并为主控板供电。
3. 在 **Options for Target → Debug** 中选择实际使用的调试器，检查调试接口配置。
4. 在 **Flash Download** 设置中确认目标芯片对应的 Flash 编程算法。
5. 单击 **Download** 或按 `F8` 下载程序。
6. 复位开发板，或进入调试模式后运行程序。

初次调试时建议先验证视觉模块。若已连接整车动力系统，请先使驱动轮悬空，避免调试过程中车辆意外移动。

### 6. 验证图像处理结果

从 [`Core/Src/main.c`](Core/Src/main.c) 的程序入口检查外设初始化和应用函数调用顺序，然后通过断点及调试器的 **Watch**、**Memory** 窗口逐步检查以下内容。

| 检查对象 | 验证内容 |
| --- | --- |
| 摄像头初始化与采集流程 | 摄像头配置是否完成，图像数据是否随画面变化而更新 |
| `Grayscale` | 灰度图像缓冲区是否包含有效数据 |
| `imo` | 执行二值化后，处理结果能否区分赛道与背景 |
| `lineinfo_s` 相关变量 | 左右边界、跳变沿数量及丢线标志是否符合实际画面 |
| `watch_o` 相关变量 | 阈值、可视范围及丢线统计是否合理 |

若应用代码已调用 LCD 初始化及绘图接口，也可通过显示屏辅助观察处理结果。

## 图像处理与参数配置

### 图像缓冲区

[`camera_process/Binarization.h`](camera_process/Binarization.h) 中声明了两个图像缓冲区。

```c
extern uint8 Grayscale[120][188];  // 灰度图像
extern uint8 imo[120][188];        // 处理后的图像
```

两个缓冲区的尺寸均为 **188 列 × 120 行**。修改图像尺寸时，应同步检查摄像头输出配置、数据搬运长度、数组定义及扫描范围，避免数组越界或图像错位。

### 主要处理接口

| 接口 | 用途 |
| --- | --- |
| `img_otsu()` | 使用大津法计算图像阈值 |
| `Binarization()` | 图像二值化处理 |
| `img_otsu_exposure_adjust()` | 曝光调整相关处理 |
| `draw_edge()` | 绘制边界线 |

函数声明见 [`Binarization.h`](camera_process/Binarization.h)，具体实现和调用条件请参阅 [`Binarization.c`](camera_process/Binarization.c) 及主程序。

### 赛道扫描参数

主要扫描参数位于 [`camera_process/scan_line.h`](camera_process/scan_line.h)。

| 宏定义 | 默认值 | 说明 |
| --- | ---: | --- |
| `base_line` | 5 | 扫描基础行 |
| `_EDGE_STORE_SIZE` | 22 | 每行可存储的最大跳变沿数量，必须为偶数 |
| `_MIN_EDGE_WIDTH` | 20 | 绝对最小赛道宽度 |
| `forward_near` | 0 | 扫描最近端 |
| `forward_far` | 115 | 扫描最远端 |

调参时建议先确认原始图像清晰、亮度适中，再检查二值化结果，最后根据实际赛道宽度、摄像头安装角度及视野调整扫描参数。每次修改后对比相同场景下的边界位置和丢线统计，便于判断参数变化的影响。

### 赛道信息结构体

- `struct lineinfo_s` 定义于 [`scan_line.h`](camera_process/scan_line.h)，用于记录单行的左右边界、跳变沿、补线位置、丢线状态，以及斑马线和中央障碍物标志。
- `struct watch_o` 定义于 [`Element_recognition.h`](camera_process/Element_recognition.h)，用于记录二值化阈值、摄像头视野、左右丢线统计及斑马线相关信息。

## 常见问题

### 编译时提示找不到 HAL 或 CMSIS 头文件

确认已安装匹配的 STM32CubeH7 固件包，并已使用 `car.ioc` 生成官方依赖。检查 `Drivers/` 目录是否完整，以及 Keil 的 **Include Paths** 是否指向实际生成的头文件目录。

### 编译时提示找不到 `type_def.h`

检查 Keil 头文件搜索路径中是否包含 `../Base`，并确认 `Base/type_def.h` 存在。

### 重新生成工程后出现未定义符号

检查 `HardWare/` 和 `camera_process/` 下对应的 `.c` 文件是否仍在 Keil 工程中并参与编译，同时确认启动文件、HAL 源文件及相关模块配置完整。

### 摄像头没有有效图像

依次检查摄像头供电、SCCB 通信、外部时钟、DCMI 数据线及同步信号，再检查摄像头输出格式、DMA 配置和图像缓冲区是否匹配。若启用了数据缓存，还应检查 DMA 缓冲区的内存可访问性及缓存一致性。

### 二值化结果不稳定或频繁丢线

先观察灰度图像，检查环境光照、曝光及摄像头安装角度，再检查大津法计算出的阈值和二值化结果。确认图像质量正常后，再调整最小赛道宽度及扫描范围。

## 开源协议

本项目采用 [MIT License](LICENSE) 开源协议。使用、修改或分发本项目时，请保留协议要求的版权声明及许可声明。

通过 STM32CubeMX 获取的 HAL、CMSIS 等第三方组件遵循各自的许可协议，使用及分发时请查阅对应组件附带的许可文件。
