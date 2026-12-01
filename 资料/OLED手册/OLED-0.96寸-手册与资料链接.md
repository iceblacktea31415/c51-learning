# 0.96 寸 OLED（SSD1306）手册与资料链接

> 整理时间：2026-11-21。当前沙箱无法直连外网下载，PDF 请用浏览器打开下面链接另存。
> 保存位置建议：`D:\Keil_project\资料\OLED手册\`

## 一、模块手册（最该看的，就是“0.96 寸 OLED 显示屏使用手册”）

中景园电子《0.96 寸 OLED 显示屏使用手册》，11 页，讲模块本身：

| 入口 | 说明 |
| --- | --- |
| https://www.jinchutou.com/shtml/b27c8c6336da8aba41a3271372988664.html | 在线全文预览（V2.0，11 页），可直接看，也可下载 |
| https://www.renrendoc.com/paper/89939969.html | 同款在线预览，备用 |
| http://www.51hei.com/bbs/dpj-108799-1.html | 51hei 论坛帖，V2.0 手册附件下载 |
| https://dl.21ic.com/download/96-322637.html | 资料包：手册 V3.0 + 4Pin IIC / 7Pin SPI 的 C51 与 STM32 例程 |

手册里值得精读的 6 处：
1. 裸屏 30pin 引脚定义与 4 针 IIC 模块引脚（GND / VCC / SCL / SDA）；
2. BS0~BS2 如何决定接口方式（IIC 与 4 线 SPI 的区别，避免买错、接错）；
3. 供电范围（3.3~5.5V）与模块上的 3.3V 稳压、电平兼容；
4. IIC 从机地址（模块默认 0x78，即 7 位地址 0x3C）；
5. IIC 通信格式：Start → 地址+W → ACK → 控制字节(0x00 命令 / 0x40 数据) → 数据 → Stop；
6. 显存组织：128×64 = 8 页 × 128 列，每字节 8 个 bit 对应竖向 8 个像素（LSB 在上）。

## 二、驱动芯片手册（写初始化序列必须查它）

《SSD1306 单片 CMOS OLED/PLED 驱动芯片手册》：

| 入口 | 说明 |
| --- | --- |
| https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf | 官方英文 datasheet（Rev 1.1，含 Charge Pump），最权威 |
| https://www.elecfans.com/soft/78/223/2025/202507106806827.html | 中文翻译版（1.66MB），命令表对照更方便 |

重点页：命令表（英文版第 28 页起）、页寻址模式与显存指针（第 25、34 页）、初始化流程示例（第 64 页 Application Example）。

## 三、在线中文手册（不用下载，浏览器直接读）

| 入口 | 说明 |
| --- | --- |
| https://wiki.lckfb.com/zh-hans/dmx/module/screen/0-96-iic-single-screen.html | 立创 wiki「0.96 寸 IIC 单色屏」，含参数、接线、显存结构、IIC 收发格式 |
| https://datasheet.eeworld.com.cn/new_part/JX040102-1,jixin,22694441.html | 技新 JX040102-1《0.96' OLED（4Pin）模块产品手册》，引脚表 + BOM |
| https://docs.waveshare.net/0.96inch_OLED_B/Resources-And-Documents/ | 微雪 0.96 寸 OLED 资料汇总（规格书、原理图、取模软件 Zimo221 / Image2Lcd） |

## 四、你手上的板子用什么参数

- 屏：0.96 寸、128×64、驱动 IC **SSD1306**（认芯片，不认尺寸）；
- 接口：4 针 IIC；
- 地址：写 0x78（7 位地址 0x3C）；
- 接线（你的普中板）：SCL → P2.1，SDA → P2.0，VCC → 5V，GND → GND；
- 现有代码：`D:\Keil_project\final-12月赛题\src\oled.c`、`iic.c`。

## 五、注意

- 本地普中资料（`D:\51单片机相关和考核要求\51单片机入门教程资料\HC6800-ES V2.0\`）内**没有** OLED 手册：按文件名搜 `OLED / SSD1306 / 1306` 只命中 LCD1602 的例程，所以这份手册需要从上面链接取。
- 网盘/论坛下载可能需要登录或积分；优先用第一、第三两组里标“在线预览”的链接。
