🤖 MediMove ServoBot

MediMove ServoBot is an advanced ESP32-based mobile robotics platform engineered for smart indoor logistics and healthcare supply chain simulation. It features a dual-tier modular architecture, low-latency Bluetooth control, and an autonomous "Smart-Sense" safety override system.

This project is a hardware implementation node within the TransitOS ecosystem, exploring the intersection of physical transit hardware and decentralized settlement kernels.

🚀 Key Technical Achievements

1. Hybrid Power Isolation (The "Brownout" Solution)

Successfully engineered a dual-rail power distribution network to eliminate the Brownout Loop—a common failure mode in ESP32 robotics where high-torque motor start-up current causes a logic-level voltage collapse.

Logic Rail: 5V stabilized rail for the ESP32 and Bluetooth transceiver.

Motor Rail: Isolated high-current 9V cell array (6x AA) for the L298N H-Bridge.

Common Ground: Shared reference point maintained while preventing inductive noise from back-propagating into the MCU logic.

2. Autonomous Safety Override (Smart Mobility)

Implemented an real-time safety layer using HC-SR04 ultrasonic telemetry.

Hardware Intercept: The system polls distance at 10Hz.

Software Logic: If an obstacle is detected within 15cm, the firmware triggers a non-maskable stop command, overriding user Bluetooth input to prevent collisions.

3. Differential Drive & Boot-Safe Logic

Boot-Safe Mapping: Remapped ENA/ENB signals to safe-boot GPIO pins to prevent "runaway" movement during the ESP32's internal bootloader sequence.

PWM Control: Leveraged hardware-level Pulse Width Modulation for smooth speed ramping and zero-radius point turns.

🛠️ Tech Stack

Microcontroller: ESP32 (32-bit Dual Core Tensilica LX6)

Motor Driver: L298N Dual H-Bridge (PWM Capable)

Communication: Bluetooth 4.2 / BLE (RFCOMM Protocol)

Sensors: HC-SR04 Ultrasonic Sensor

Firmware: C++ / Arduino / PlatformIO

Ecosystem Integration: TransitOS Backend

🔌 Circuit & GPIO Configuration

// --- PIN MAPPING ---
ENA (Left PWM)    -> GPIO 13
IN1 / IN2 (Left)  -> GPIO 27 / 26
IN3 / IN4 (Right) -> GPIO 25 / 33
ENB (Right PWM)   -> GPIO 32
Trigger (US)      -> GPIO 5
Echo (US)         -> GPIO 18
Status LED        -> GPIO 2


💻 Firmware Logic & Control Flow

The firmware is designed with a high-priority safety loop:

Kernel Boot: Pins are initialized to a safe LOW state.

Telemetry Phase: The HC-SR04 calculates distance via time-of-flight math.

Command Phase: Bluetooth Serial buffer is polled for ASCII instructions.

Logic Execution: * F (Forward) -> Parallel Forward Polarity (only if distance > 15cm).

B (Backward) -> Parallel Reverse Polarity.

L / R (Turns) -> Opposing polarity for agility.

S (Stop) -> H-Bridge braking.

⚙️ Deployment Instructions

Prerequisites: Install VS Code + PlatformIO.

Hardware Prep: Remove L298N jumper caps to enable external PWM wires on ENA and ENB.

Flashing: Connect ESP32 via USB and run pio run --target upload.

Control: Pair your device with MediMove_ServoBot and use any Bluetooth Terminal application.

📈 Future Scope

Firebase Integration: Real-time logging of delivery timestamps and path efficiency.

Payload Management: Integration of a servo-controlled tray for automated supply drop-offs.

Vision Processing: Upgrading to ESP32-CAM for QR-code based indoor navigation.

Project Lead: Dev 1 | Part of CodeSangram 2024
