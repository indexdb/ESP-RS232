# ESP32 Wireless SCPI Adapter for Kikusui PLZ164W
# ESP32 无线 SCPI 转换器，支持 Kikusui PLZ164W 电子负载

*ESP32 wireless SCPI adapter for Kikusui PLZ164W electronic load*  
*ESP32 无线 SCPI 转换器，用于 Kikusui PLZ164W 电子负载*

> This project is based on the [ESP32 RS232 Wireless Adapter](https://www.elektormagazine.com/articles/esp32rs232-adapter-wireless-link), originally designed to support instruments like Keithley SourceMeter 2400.  
> 在此基础上，固件已修改以支持 **Kikusui PLZ164W**，并优化了固件上传方式，PCB 也重新设计。
>
> On this basis, the firmware has been modified to support **Kikusui PLZ164W**, firmware upload process has been optimized, and the PCB has been redesigned.
>
> <img src="images/pic4.png" alt="PCB 示意图 | PCB Diagram" style="zoom:80%;" />
>
> 

---

## 功能概览 | Features

- 将 **Kikusui PLZ164W** RS232 接口数据转换为无线，并发布到 **MQTT**（兼容 Home Assistant）  
  Convert RS232 data from **Kikusui PLZ164W** to wireless and publish to **MQTT** (compatible with Home Assistant)  

- 实时查看电子负载状态，远程控制电流、电压等参数  
  Monitor electronic load status in real-time and control current, voltage, etc. remotely  

- 使用 **SCPI 协议**，可移植到其他支持串口与 SCPI 的设备  
  Uses **SCPI protocol**, can be adapted to other serial devices supporting SCPI  

- 优化 ESP32 固件上传流程，支持更稳定的无线通信  
  Optimized ESP32 firmware upload process for more stable wireless communication  
  
- <img src="images/pic3.png" alt="PCB 示意图 | PCB Diagram" style="zoom:80%;" />

---

## 硬件设计 | Hardware

- ESP32 MCU  
- 自定义 PCB（改进了 RS232 接口连接和供电设计）  
  Custom PCB (improved RS232 interface connection and power design)  

- 支持标准 DB9 或 3.5mm RS232 接口连接到 Kikusui PLZ164W  
  Supports standard DB9 or 3.5mm RS232 connection to Kikusui PLZ164W  

- 可通过 Wi-Fi 与 MQTT 服务器通信  
  Communicates with MQTT server via Wi-Fi  
  
- <img src="images/pic1.jpg" alt="PCB 示意图 | PCB Diagram" style="zoom:50%;" />

---

## 安装与使用 | Installation & Usage

1. **固件烧录 / Firmware Upload**  
   - 使用 Arduino IDE 或 PlatformIO 烧录 ESP32 固件  
     Upload ESP32 firmware using Arduino IDE or PlatformIO  
   - 支持 OTA 或串口上传  
     Supports OTA or serial upload  

2. **连接电子负载 / Connect the Load**  
   - 将 ESP32 PCB RS232 接口与 Kikusui PLZ164W 对接  
     Connect the ESP32 PCB RS232 interface to the Kikusui PLZ164W  
   - 确认负载已开启并处于待机状态  
     Make sure the load is powered on and in standby mode  

3. **配置 MQTT / Configure MQTT**  
   - 设置 Wi-Fi SSID 和密码  
     Set Wi-Fi SSID and password  
   - 设置 MQTT 服务器地址与主题  
     Set MQTT server address and topics  

4. **控制与监控 / Control & Monitoring**  
   - Home Assistant 自动发现设备  
     Devices are auto-discovered in Home Assistant  
   - 可读取电流、电压、功率等数据  
     Read current, voltage, power, and other parameters  
   - 可发送 SCPI 命令进行控制  
     Send SCPI commands for remote control  