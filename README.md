# 🚗 STM32F446RE Bluetooth Controlled Car

A multi-peripheral embedded vehicle built on the **STM32F446RE Nucleo-64** board. The car is controlled wirelessly over Bluetooth UART, features real-time forward acceleration/speed monitoring via an SPI accelerometer, displays live status on an I2C LCD, automatically toggles headlights using a digital LDR sensor, and implements smooth differential PWM turning with jerk prevention.

---

## 📸 Project Showcase

### Hardware Build
![Bluetooth Controlled Car](docs/images/car_photo.jpg)

### System Wiring Diagram
![System Wiring Diagram](docs/images/circuit_diagram.png)

---

## ✨ Key Features

* **Safety-First State Machine:** Boots into **Standby Mode** on power-on or reset—all movement commands are locked until explicitly switched to **Active Mode**.
* **Wireless Bluetooth Control (UART):** Controlled via an **HC-06** module using the Android **Serial Bluetooth Terminal** app.
* **Motion & Speed Monitoring (SPI):** Uses an **ADXL345** accelerometer mounted with its **Y-axis facing forward** to track forward acceleration and estimate speed.
* **Dynamic Software Calibration:** Automatically runs software zero-offset calibration on the ADXL345 whenever the operating mode changes.
* **Overspeed Alert:** Automatically sends a `"Slow Down"` warning to the Bluetooth terminal app if the estimated speed exceeds **5 m/s**.
* **Smooth Turning & Jerk Prevention:** Uses gradual PWM ramping and differential wheel speed control (inner wheels slower, outer wheels faster) to eliminate sudden mechanical jerks.
* **Automatic Headlights (Digital GPIO):** Reads an **LDR module's digital output (`D0`)** directly—no ADC required—to toggle the headlight LED in low light.
* **Live Status Display (I2C):** Outputs current mode and telemetry on a **16x2 I2C LCD** (PCF8574 backpack).
* **Software Floating-Point Math:** Built without hardware FPU (`-mfloat-abi=soft`), demonstrating portable software float configuration in STM32CubeIDE.

---

## 🛠️ Hardware & Peripherals

| Component | Protocol / Interface | Role in System |
| :--- | :--- | :--- |
| **STM32F446RE Nucleo-64** | ARM Cortex-M4 MCU | Main controller (external power via `JP5` set to **E5V**) |
| **ADXL345 Accelerometer** | SPI | Forward motion sensing (Y-axis aligned forward) & overspeed detection |
| **HC-06 Bluetooth Module** | UART | Wireless command reception & terminal alert transmission |
| **16x2 LCD + PCF8574 Backpack** | I2C | Displays operating mode (`Standby` / `Active`) and status |
| **L298N Dual H-Bridge** | PWM + GPIO | Drives 4 DC motors (2 Left on `OUT1/2`, 2 Right on `OUT3/4`) |
| **LDR Sensor Module** | Digital GPIO (`D0`) | Ambient light detection for automatic headlight control (no ADC) |
| **Indicator & Headlight LEDs** | PWM / GPIO | Left/Right turn indicators and front headlight |
| **Power Supply** | 2S LiPo (7.4V) + 9V Cell | 2S pack powers motors (`VMS`); 9V cell for testing; common GND shared |

### Pinout Mapping (Nucleo-64 CN7 / CN10 Headers)

| Peripheral | Signal | MCU Pin | Nucleo Header Pin | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **ADXL345 (SPI)** | `SCLK` | `PB3` | `CN10-31` | SPI Clock |
| | `SDO` (MISO) | `PB4` | `CN10-27` | Master $\leftarrow$ Slave |
| | `SDA` (MOSI) | `PB5` | `CN10-29` | Master $\rightarrow$ Slave |
| | `CS / NSS` | `PB6` | `CN10-17` | Chip Select (`3.3V` powered) |
| **HC-06 (UART)** | `RXD` | `PA9` | `CN10-21` | MCU TX $\rightarrow$ HC-06 RX (`5V` powered) |
| | `TXD` | `PA10` | `CN10-33` | MCU RX $\leftarrow$ HC-06 TX |
| **I2C LCD 1602** | `SCL` | `PB8` | `CN10-3` | I2C Clock (`5V` powered) |
| | `SDA` | `PB9` | `CN10-5` | I2C Data |
| **LDR Sensor** | `D0` | `PA0` | `CN7-28` | Direct digital input (no ADC) |
| **L298N Driver** | `ENA` (Left PWM) | `PC6` | `CN10-4` | PWM speed control (Left motors) |
| | `ENB` (Right PWM) | `PC7` | `CN10-19` | PWM speed control (Right motors) |
| | `IN1` / `IN2` | `PB12` / `PB2` | `CN10-16` / `CN10-22` | Left direction control |
| | `IN3` / `IN4` | `PA1` / `PA4` | `CN7-30` / `CN7-32` | Right direction control |
| **LEDs** | Left Indicator | `PB0` | `CN7-34` | PWM / GPIO with $220\,\Omega$ resistor |
| | Right Indicator | `PB1` | `CN10-24` | PWM / GPIO with $220\,\Omega$ resistor |
| | Headlight | `PC3` | `CN7-37` | Triggered by LDR `D0` |

> **Power Note:** All modules share a **Common Ground (`GND`)**. The HC-06 and I2C LCD run on **5V**, while the ADXL345 runs strictly on **3.3V**. Ensure jumper **`JP5`** on the Nucleo board is set to **E5V (Pins 2–3)** when running on external power.

---

## 🎮 Controls & Operating Modes

On power-up or hardware reset, the system defaults to **Standby Mode** for safety. Movement commands are ignored until the vehicle is switched to **Active Mode**.

| Command | Action | Description |
| :---: | :--- | :--- |
| **`s`** | **Active Mode** | Unlocks motor controls and triggers ADXL345 software calibration |
| **`d`** | **Standby Mode** | Stops all motors, locks movement commands, and recalibrates ADXL345 |
| **`2`** | **Forward** | Smoothly ramps PWM to drive forward |
| **`4`** | **Reverse** | Drives in reverse |
| **`3`** | **Left Turn** | Differential turn (left wheels slower, right wheels faster) + Left Indicator |
| **`1`** | **Right Turn** | Differential turn (right wheels slower, left wheels faster) + Right Indicator |

* **Overspeed Warning:** If the forward speed calculated from the ADXL345 Y-axis exceeds **$5\text{ m/s}$**, the STM32 transmits `"Slow Down"` over UART to the Bluetooth terminal.

---

## 🧭 ADXL345 Orientation & Calibration

* **Axis Alignment:** The ADXL345 breakout board is physically mounted on the chassis so that its **Y-axis points straight forward**. Consequently, the firmware reads the **Y-axis** register data to measure forward acceleration and compute velocity.
* **Mode-Change Software Calibration:** To prevent sensor drift and baseline offset errors from skewing speed readings, a **software calibration routine** runs automatically whenever the car switches between **Standby** and **Active** modes, capturing a fresh zero-reference offset.

---

## 💻 Setup, Build & Flashing Guide

### 1. Install STM32CubeIDE
1. Download **STM32CubeIDE** from the official STMicroelectronics page: [STM32CubeIDE Download](https://www.st.com/en/development-tools/stm32cubeide.html) (requires a free myST account).
2. Run the installer with administrator privileges and accept the ST-LINK USB driver installation.
3. Launch STM32CubeIDE and select a workspace directory.

### 2. Import the Project
1. Clone this repository:
   ```bash
   git clone https://github.com/<your-username>/<your-repo-name>.git
   ```
2. In STM32CubeIDE, go to **File → Open Projects from File System...**
3. Click **Directory...**, select the `Firmware/` folder inside the cloned repo, and click **Finish**.

### 3. Configure Software Floating-Point (No FPU)
This project uses **software floating-point emulation** instead of the Cortex-M4 hardware FPU. To verify or enable this setting in STM32CubeIDE:
1. Right-click the project in **Project Explorer** → **Properties**.
2. Navigate to **C/C++ Build → Settings → Tool Settings → MCU/MPU Settings**.
3. Set **Floating-point unit** to **`None`**.
4. Set **Floating-point ABI** to **`Software implementation (-mfloat-abi=soft)`**.
5. *(Optional, if using `sprintf`/`printf` with `%f`)*: Check **Use float with printf from newlib-nano (`-u _printf_float`)** under **MCU/MPU Settings**.
6. Click **Apply and Close**, then rebuild (**Project → Build Project**).

### 4. Flash to STM32F446RE
1. Connect the Nucleo-64 board to your PC via USB (ensure `JP5` is on `U5V` while flashing over USB, then switch to `E5V` for external battery operation).
2. Click **Run → Run** (or press `Ctrl + F11`) to flash the firmware via the onboard ST-LINK/V2-1.

### 5. Connect via Bluetooth App
1. Install [**Serial Bluetooth Terminal**](https://play.google.com/store/apps/details?id=de.kai_morich.serial_bluetooth_terminal) (by Kai Morich) on your Android phone.
2. Pair your phone with **`HC-06`** in Android Bluetooth settings (default PIN: `1234` or `0000`).
3. Open **Serial Bluetooth Terminal**, go to **Devices → Bluetooth Classic**, and select **HC-06**.
4. Send **`s`** to enter Active Mode and use **`1`, `2`, `3`, `4`** to drive.

---

## 🐛 Challenges & Bugs Solved

### 1. Motor Jerking & Rough Turns
* **Problem:** Applying instant 100% PWM duty cycle caused wheel slip and mechanical jerks, and turning by completely stopping one side made turns abrupt.
* **Solution:** Implemented **gradual PWM ramping** to accelerate smoothly from rest, combined with **differential speed turning**—reducing PWM on the inner wheels while increasing PWM on the outer wheels for smooth, controlled arcs.

### 2. LCD Text Overlapping Between Modes
* **Problem:** Switching between **Standby Mode** and **Active Mode** caused leftover characters from the previous mode's message to remain on screen, overlapping with the new text.
* **Solution:** Triggered an explicit LCD clear (or fixed-width space padding) on every mode transition so the display refreshes cleanly without ghost characters.

---

## 📂 Repository Structure

```text
├── Firmware/               # Compilable STM32CubeIDE project (Core/Inc, Core/Src, Drivers, .ld)
├── docs/
│   └── images/             # Car build photo & system wiring diagram
├── .gitignore              # Excludes Debug/, binaries, and IDE metadata
├── LICENSE                 # MIT License
└── README.md               # Project documentation
```

---

## 📄 License

This project is open-source and available under the [MIT License](LICENSE).