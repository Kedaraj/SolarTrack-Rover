
# ☀️ SolarTrack Rover
### Mobile Solar Tracking Robotic System

<p align="center">
  <img src="[images/robot.jpg](https://i.ibb.co/XrR0t224/Whats-App-Image-2026-11-24-at-17-13-41.jpg)" width="700" alt="SolarTrack Rover">
</p>

<p align="center">
  <b>A mobile robotic platform with automatic solar tracking and Wi-Fi-based robot control.</b>
</p>

---

## 📌 About the Project

**SolarTrack Rover** is a mobile robotic platform integrated with a solar tracking mechanism. The system combines mobile robotics, embedded systems, and renewable energy technology.

The solar tracking mechanism uses four Light Dependent Resistors (LDRs) to detect the direction of maximum sunlight. An Arduino UNO processes the sensor readings and controls two MG995 servo motors to adjust the solar panel's tilt.

The mobile platform is controlled using an ESP32 and BTS7960 motor drivers. The ESP32 hosts a Wi-Fi control webpage through which the robot can be operated using a smartphone or computer.

The project aims to combine solar tracking, robotic mobility, embedded control, and wireless operation into a single prototype.

---

## 🎯 Project Objectives

- Develop a mobile robotic platform.
- Implement automatic solar tracking using LDR sensors.
- Adjust solar panel orientation according to sunlight intensity.
- Control the mobile robot wirelessly using Wi-Fi.
- Implement forward, backward, left, right, and stop functionality.
- Provide adjustable motor speed through a web interface.
- Explore the integration of renewable energy and robotics.

---

## ⚙️ Features

- ☀️ Automatic solar tracking
- 🔆 Four-LDR sunlight sensing
- 🔄 Dual-servo panel tilt mechanism
- 🚗 Four-wheel robotic platform
- 📡 ESP32 Wi-Fi access point
- 🌐 Web-based robot controller
- 🎮 Forward, backward, left, right, and stop controls
- ⚡ Adjustable motor speed
- 🛠️ Modular Arduino and ESP32 controllers

---

## 🧰 Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino UNO | 1 | Solar tracking controller |
| ESP32 | 1 | Wireless rover controller |
| LDR Sensors | 4 | Sunlight detection |
| 10kΩ Resistors | 4 | LDR voltage dividers |
| MG995 Servo Motors | 2 | Solar panel positioning |
| L298N Motor Driver | 1 | Horizontal tracking motor control |
| BTS7960 Motor Drivers | 2 | Mobile robot motor control |
| DC Geared Motors | 4 | Robot movement |
| Solar Panel | 1 | Solar energy collection |
| Battery | 1 | Power source |
| Robot Chassis | 1 | Mechanical platform |
| Jumper Wires | As required | Electrical connections |

---

## 🧠 System Architecture

The project is divided into two independent control systems.

### 1. Solar Tracking System

Controlled by the Arduino UNO.

- Four LDR sensors detect sunlight.
- The Arduino compares the sensor readings.
- Two MG995 servo motors adjust the solar panel's tilt.
- An L298N motor driver controls the horizontal tracking motor.

### 2. Mobile Robot System

Controlled by the ESP32.

- Two BTS7960 motor drivers.
- Four DC motors configured in left and right motor groups.
- ESP32 Wi-Fi access point.
- Web-based control interface.
- Speed adjustment from 0 to 220 PWM duty.

---

## 📐 System Block Diagram

```mermaid
flowchart TD
    A[Sunlight] --> B[4 LDR Sensors]
    B --> C[Arduino UNO]
    C --> D[2 MG995 Servos]
    C --> E[L298N Driver]
    E --> F[Horizontal Tracking Motor]

    G[Mobile Web Interface] --> H[ESP32]
    H --> I[Left BTS7960]
    H --> J[Right BTS7960]
    I --> K[Left Motors]
    J --> L[Right Motors]
```

---

## 🔌 Circuit Connections

### Arduino UNO - LDR Sensors

| Sensor | Arduino Pin |
|---|---|
| Top Left LDR | A0 |
| Top Right LDR | A1 |
| Bottom Left LDR | A2 |
| Bottom Right LDR | A3 |

Each LDR uses a 10kΩ resistor.

### LDR Voltage Divider

```text
5V
 |
[LDR]
 |
 +------ Arduino Analog Input
 |
[10kΩ]
 |
GND
```

Repeat this circuit for all four LDR sensors.

---

### Arduino UNO - MG995 Servo Motors

| Servo | Signal Pin |
|---|---|
| MG995 Servo 1 | D9 |
| MG995 Servo 2 | D10 |

| Servo Wire | Connection |
|---|---|
| Red | External 5–6V supply |
| Brown/Black | GND |
| Orange/Yellow | Arduino signal pin |

> **Important:** MG995 servo motors require an external power supply capable of delivering sufficient current. Do not power them directly from the Arduino UNO 5V pin.

The servo power supply GND must be connected to Arduino GND.

---

### Arduino UNO - L298N

| L298N Pin | Arduino UNO |
|---|---|
| ENA | D5 |
| IN1 | D6 |
| IN2 | D7 |
| OUT1 | DC Motor |
| OUT2 | DC Motor |

The motor power supply must match the motor specifications.

---

### ESP32 - BTS7960 Motor Drivers

#### Left BTS7960

| BTS7960 | ESP32 |
|---|---|
| RPWM | GPIO25 |
| LPWM | GPIO26 |

#### Right BTS7960

| BTS7960 | ESP32 |
|---|---|
| RPWM | GPIO27 |
| LPWM | GPIO14 |

The enable and logic supply connections must follow the specific BTS7960 module's wiring requirements.

---

## 🚗 Motor Configuration

The mobile robot uses four motors grouped into two sides.

| Motor Group | Connection |
|---|---|
| Left-side motors | Left BTS7960 |
| Right-side motors | Right BTS7960 |

The motors on each side can be connected in parallel only if the driver, wiring and power supply can safely handle their combined current.

### Movement Logic

| Command | Left Side | Right Side |
|---|---|---|
| Forward | Forward | Forward |
| Backward | Backward | Backward |
| Left | Backward | Forward |
| Right | Forward | Backward |
| Stop | Stop | Stop |

The motor direction may need to be reversed by swapping the motor wires or adjusting the control logic.

---

## 📡 Wi-Fi Control

The ESP32 creates its own Wi-Fi access point.

| Parameter | Value |
|---|---|
| Wi-Fi SSID | SolarTrack-Rover |
| Password | Rover1234 |
| IP Address | 192.168.4.1 |
| Web Server Port | 80 |

### How to Connect

1. Power on the ESP32.
2. Open Wi-Fi settings on your smartphone.
3. Connect to `SolarTrack-Rover`.
4. Enter the password `Rover1234`.
5. Open a browser.
6. Enter:

```text
http://192.168.4.1
```

7. Use the webpage buttons to control the robot.

---

## 🎮 Web Controller

The ESP32 web interface provides:

- Forward control
- Backward control
- Left control
- Right control
- Stop control
- Motor speed slider

### Speed Control

The speed slider uses a range of:

```text
0 - 220
```

The ESP32 uses 8-bit PWM, which supports a duty range of 0–255.

The slider's maximum value of 220 is below the maximum PWM duty.

---

## ☀️ Solar Tracking Working Principle

The solar tracking system uses four LDR sensors arranged in a quadrant configuration.

```text
       ┌───────────┐
       │ LDR1 │ LDR2 │
       │──────┼──────│
       │ LDR3 │ LDR4 │
       └───────────┘
```

The four sensors detect sunlight intensity from different directions.

The Arduino UNO calculates:

- Left-side average intensity
- Right-side average intensity
- Top-side average intensity
- Bottom-side average intensity

The controller compares these values and adjusts the panel position.

### Tracking Logic

1. Read all four LDR sensors.
2. Calculate left and right average values.
3. Calculate top and bottom average values.
4. Compare the sensor readings.
5. Adjust the tracking mechanism if the difference exceeds the threshold.
6. Stop or hold the panel position when the readings are sufficiently balanced.
7. Repeat the process continuously.

A deadband threshold is used to prevent unnecessary movement and vibration.

---

## 🖥️ Software Requirements

### Arduino UNO

- Arduino IDE
- Servo library

### ESP32

- Arduino IDE
- ESP32 board package
- Arduino-ESP32 3.x

---

## 📂 Repository Structure

```text
SolarTrack-Rover/
│
├── README.md
│
├── solar-tracking/
│   └── solar_tracker.ino
│
├── robot-control/
│   └── esp32_rover.ino
│
├── docs/
│   ├── circuit.md
│   └── project-details.md
│
├── images/
│   └── robot.jpg
│
└── videos/
```

---

## 🚀 Installation and Setup

### Step 1: Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/SolarTrack-Rover.git
```

### Step 2: Open Solar Tracking Code

Open:

```text
solar-tracking/solar_tracker.ino
```

Upload it to the Arduino UNO.

### Step 3: Open Rover Control Code

Open:

```text
robot-control/esp32_rover.ino
```

Upload it to the ESP32.

### Step 4: Connect the Robot

Connect the mobile device to the ESP32 access point.

### Step 5: Open the Controller

Navigate to:

```text
http://192.168.4.1
```

---

## 🔋 Power System

The power system should be designed according to the electrical requirements of the motors, servos, controllers and solar charging system.

A proposed arrangement:

```text
Solar Panel
    |
Solar Charge Controller
    |
Battery
    |
Power Distribution
    |
    +---- Motor Drivers
    |
    +---- ESP32 Supply
    |
    +---- Arduino Supply
    |
    +---- Regulated Servo Supply
```

### Power Safety

- Use a suitable battery and charge controller.
- Use regulated supplies where required.
- Do not power high-current motors from the Arduino or ESP32.
- Keep controller and driver grounds common where required.
- Verify motor-driver current limits.
- Use suitable wire sizes and fuses.
- BTS7960 is a motor driver, not a voltage regulator.
- Do not assume the solar panel directly powers the motors without an appropriate power system.

---

## 🧪 Testing

### Solar Tracker Testing

- Test each LDR individually.
- Verify analog readings.
- Test each servo independently.
- Verify horizontal motor direction.
- Adjust tracking threshold.
- Test tracking under varying light conditions.

### Rover Testing

- Test each motor independently.
- Test forward and backward movement.
- Test turning.
- Test stop functionality.
- Test speed slider.
- Test Wi-Fi connection.
- Test on the ground only after safe bench testing.

---

## 🔮 Future Improvements

- Battery voltage monitoring.
- Solar panel voltage monitoring.
- Solar power measurement.
- Current monitoring.
- Automatic low-battery protection.
- GPS integration.
- Autonomous navigation.
- Obstacle detection.
- Distance sensors.
- Emergency stop.
- Solar tracking data logging.
- Mobile-friendly dashboard improvements.
- Automatic return-to-home functionality.
- Solar panel position feedback.
- Limit switches for mechanical protection.

---

## ⚠️ Safety

- Keep wheels elevated during initial motor testing.
- Secure the solar panel mechanically.
- Avoid servo movement beyond mechanical limits.
- Use suitable motor supplies.
- Never short battery terminals.
- Protect electronics from water and dust.
- Use fuses where appropriate.
- Disconnect power before changing wiring.

---

## 📸 Project Gallery

Add your project photos and videos to the repository.

Example:

```markdown
![SolarTrack Rover](images/robot.jpg)
```

---

## 👨‍💻 Project Contributors

Add contributor information here.

---

## 📜 License

This project is intended for educational, research and prototyping purposes.

You may choose an open-source license such as MIT.

---

## ⭐ Support

If you find this project interesting, consider giving the repository a star on GitHub.

---

<p align="center">
  <b>Built with Arduino, ESP32, Robotics and Renewable Energy ☀️</b>
</p>
```

### Before uploading to GitHub

- Put your actual robot image in `images/robot.jpg`.
- Replace `YOUR_USERNAME` in the clone command with your GitHub username.
- Make sure the `.ino` filenames match the filenames in your repository.
- Add your circuit images to `docs/` or `images/`.

If you want, I can also prepare a **professional GitHub README with badges, animated GIF, circuit images, project screenshots, table of contents and a polished GitHub-style layout**.
