# 🐔 Hentelligence - Smart Poultry Monitoring System

<div align="center">

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/platform-ESP32-green.svg)
![IoT](https://img.shields.io/badge/IoT-Blynk-orange.svg)
![Status](https://img.shields.io/badge/status-active-success.svg)

**An intelligent IoT-based poultry farm management system with automated feeding, lighting control, and AI-powered health monitoring.**

[Features](#-features) • [Hardware](#-hardware-requirements) • [Setup](#-quick-start) • [Documentation](#-documentation) • [Contributing](#-contributing)

</div>

---

## 📖 Overview

Hentelligence is a complete smart farming solution designed for poultry farms, combining automated feeding schedules, intelligent lighting control, and real-time health monitoring through sound analysis. The system helps farmers optimize operations, reduce labor costs, and maintain healthier flocks.

### Key Capabilities
- 🍽️ **Automated Feeding** - Three customizable daily feeding schedules
- 💡 **Smart Lighting** - Time-based lighting control for optimal egg production
- 🎤 **Health Monitoring** - AI-powered sound detection for illness alerts
- 📱 **Remote Control** - Manage your farm from anywhere via Blynk mobile app
- ⏰ **Flexible Scheduling** - Easy-to-configure feeding and lighting times
- 🔔 **Real-time Alerts** - Instant notifications for health issues

---

## ✨ Features

### Feeding Control
- **Automated Scheduling**: Set up to 3 daily feeding times
- **Manual Override**: Feed on-demand with customizable duration (5-60 seconds)
- **Servo-Driven Auger**: Precise feed dispensing with MG995 servo motor
- **Visual Feedback**: Built-in LED indicators during feeding cycles

### Lighting Management
- **Smart Scheduling**: Time-based ON/OFF control (default: 6 PM - 10 PM)
- **Manual Override**: Take full control when needed
- **Auto-Resume**: Returns to schedule when manual mode disabled
- **Relay Control**: Safe AC light switching via relay module

### Health Monitoring
- **Sound Analysis**: Detects abnormal chicken vocalizations
- **AI Integration**: Supports Edge Impulse ML models on Arduino Nano 33 BLE Sense
- **Real-time Alerts**: Instant notifications via Blynk LED widget
- **Continuous Monitoring**: 24/7 surveillance of flock health

### Connectivity
- **Blynk IoT**: Cloud-based control and monitoring
- **WiFi Enabled**: Remote access from anywhere
- **Time Sync**: Automatic time synchronization via NTP
- **Persistent Settings**: Schedules survive power outages

---

## 🛠️ Hardware Requirements

### Main Components

| Component | Specification | Quantity | Purpose |
|-----------|---------------|----------|---------|
| ESP32 DevKit | ESP32-WROOM-32 or ESP32-C3 | 1 | Main controller |
| Arduino Nano 33 BLE Sense | Rev 2 (with microphone) | 1 | Sound detection |
| MG995 Servo Motor | Metal gear, 15kg-cm torque | 1 | Feeder auger control |
| 5V Relay Module | 1-channel, optocoupler | 1 | AC light switching |
| Power Supply | 5V 3A USB adapter | 1 | System power |
| Jumper Wires | Male-to-Female | 10-15 | Connections |

### Optional Components
- 10kΩ resistor (pull-down for GPIO 21)
- Enclosure box (weatherproof)
- Status LED indicators
- Backup power (UPS/battery)

### Cost Estimate
**Total Hardware Cost**: ~$40-60 USD

---

## 📐 Wiring Diagram

### ESP32 Connections
```
ESP32 DevKit          Component
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
GPIO 18    ───────►  Servo Signal (Yellow/Orange)
GPIO 19    ───────►  Relay IN
GPIO 21    ───────►  Nano 33 BLE D2 (Sound signal)
5V         ───────►  Servo VCC, Relay VCC
GND        ───────►  All component GND (shared)
```

### Nano 33 BLE Sense to ESP32
```
Nano 33 BLE          ESP32
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
D2 (Output)  ──────►  GPIO 21 (Input)
GND          ──────►  GND (CRITICAL!)
VIN          ◄──────  5V (optional)
```

### Signal Logic
- **Sound Sensor**: LOW (0V) = Normal, HIGH (3.3V) = Anomaly
- **Relay**: LOW = Lights ON, HIGH = Lights OFF (inverted for active-low relay)

**Full wiring diagrams available in [WIRING_GUIDE.md](docs/WIRING_GUIDE.md)**

---

## 🚀 Quick Start

### 1. Clone Repository
```bash
git clone https://github.com/yourusername/hentelligence.git
cd hentelligence
```

### 2. Hardware Setup
1. Connect ESP32, servo, relay, and Nano 33 BLE according to wiring diagram
2. Ensure common ground between all components
3. Connect 5V 3A power supply

### 3. Software Setup

#### Install Arduino IDE
1. Download [Arduino IDE 2.x](https://www.arduino.cc/en/software)
2. Install ESP32 board support:
   - File → Preferences
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Tools → Board → Boards Manager → Search "ESP32" → Install

#### Install Required Libraries
In Arduino IDE Library Manager, install:
- **Blynk** (by Volodymyr Shymanskyy)
- **ESP32Servo**
- WiFi (built-in with ESP32 board)

### 4. Configure Blynk

#### Create Blynk Account
1. Download **Blynk IoT** app (iOS/Android)
2. Sign up at [blynk.cloud](https://blynk.cloud)
3. Create new template (or use existing)

#### Your Credentials
```cpp
Template ID:  TMPL6Z16Y14wl
Template Name: Hentelligence
Auth Token:   w-LdkU6xE7cM-r8mQ0XYU-qJkXdeNweR
```

**Complete Blynk setup instructions in [BLYNK_SETUP_GUIDE.md](docs/BLYNK_SETUP_GUIDE.md)**

### 5. Upload Code

#### For ESP32 (Main Controller)
1. Open `hentelligence_blynk/hentelligence_blynk.ino`
2. Update WiFi credentials:
   ```cpp
   char ssid[] = "YOUR_WIFI_SSID";
   char pass[] = "YOUR_WIFI_PASSWORD";
   ```
3. Select: Tools → Board → ESP32 Dev Module
4. Select correct COM port
5. Click Upload
6. Open Serial Monitor (115200 baud)

#### For Nano 33 BLE Sense (Sound Monitor)
1. Open `hentelligence_nano33ble/hentelligence_nano33ble_digital.ino`
2. Select: Tools → Board → Arduino Nano 33 BLE
3. Select correct COM port
4. Click Upload

### 6. Configure Dashboard
1. Open Blynk mobile app
2. Add 9 widgets (LED, Button, Sliders, Time Inputs, Switches)
3. Link to datastreams V0-V8
4. Set default schedules
5. Save and test

**Detailed dashboard setup in [BLYNK_SETUP_GUIDE.md](docs/BLYNK_SETUP_GUIDE.md)**

---

## 📱 Blynk Dashboard

### Widget Configuration

| Widget | Datastream | Type | Purpose |
|--------|------------|------|---------|
| 🔴 Illness Alert | V0 | LED | Sound anomaly indicator |
| 🍽️ Feed Now | V4 | Button | Manual feeding trigger |
| ⏱️ Feed Duration | V1 | Slider | Duration 5-60 seconds |
| ⏰ Scheduler 1 | V5 | Time Input | First feeding (6 AM) |
| ⏰ Scheduler 2 | V6 | Time Input | Second feeding (12 PM) |
| ⏰ Scheduler 3 | V7 | Time Input | Third feeding (6 PM) |
| 🔓 Manual Override | V3 | Switch | Enable manual light control |
| 💡 Light Control | V2 | Switch | Lights ON/OFF |
| ⏰ Light Schedule | V8 | Time Input | Auto ON/OFF times |

### Mobile App Screenshot Placeholder
```
┌────────────────────┐
│  🔴 ILLNESS ALERT  │
├────────────────────┤
│   [FEED NOW]       │
│   Duration: 10s    │
├────────────────────┤
│  ⏰ Feed Times     │
│   06:00 AM         │
│   12:00 PM         │
│   06:00 PM         │
├────────────────────┤
│  💡 Lights         │
│   Manual: OFF      │
│   Status: OFF      │
│   Schedule: 6-10PM │
└────────────────────┘
```

---

## 🧠 Edge Impulse Integration (Optional)

### Train Custom Sound Detection Model

1. **Collect Audio Data**
   - Record 30+ minutes of normal chicken sounds
   - Record 30+ minutes of distress/illness sounds
   - Use Nano 33 BLE microphone or smartphone

2. **Create Edge Impulse Project**
   - Sign up at [edgeimpulse.com](https://edgeimpulse.com)
   - Create project: "Hentelligence Sound Detection"
   - Upload audio samples

3. **Train Model**
   - Configure impulse: 1000ms window, MFE processing
   - Design neural network
   - Train and test (target 85%+ accuracy)

4. **Deploy to Nano 33 BLE**
   - Export as Arduino library
   - Install in Arduino IDE
   - Update `hentelligence_nano33ble_digital.ino`
   - Uncomment Edge Impulse inference code

**Complete ML training guide in [EDGE_IMPULSE_GUIDE.md](docs/EDGE_IMPULSE_GUIDE.md)**

---

## 📊 System Architecture

```
┌─────────────────────────┐
│     Blynk Cloud         │
│   (Remote Control &     │
│    Monitoring)          │
└───────────┬─────────────┘
            │ WiFi
            ▼
┌─────────────────────────┐
│   ESP32 DevKit          │
│   (Main Controller)     │
│   • Servo Control       │
│   • Relay Control       │
│   • Time Scheduling     │
│   • Blynk Integration   │
└──────┬──────────────────┘
       │
       │ GPIO 21 (Digital Signal)
       │ LOW = Normal, HIGH = Anomaly
       │
       ▼
┌─────────────────────────┐
│ Arduino Nano 33 BLE     │
│      Sense              │
│   • Audio Capture       │
│   • ML Inference        │
│   • Anomaly Detection   │
└─────────────────────────┘
```

---

## 📂 Repository Structure

```
hentelligence/
├── README.md                           # This file
├── LICENSE                             # MIT License
├── .gitignore                          # Git ignore rules
│
├── hentelligence_blynk/               # Main ESP32 code
│   ├── hentelligence_blynk.ino        # Blynk version (recommended)
│   └── README.md                       # Quick start for this version
│
├── hentelligence_esp32/               # Arduino IoT Cloud version
│   ├── hentelligence_esp32.ino        # Alternative cloud platform
│   ├── thingProperties.h
│   └── arduino_secrets.h
│
├── hentelligence_nano33ble/           # Sound detection module
│   ├── hentelligence_nano33ble_digital.ino  # Digital output version
│   ├── hentelligence_nano33ble.ino          # BLE version (legacy)
│   └── README.md
│
├── docs/                              # Documentation
│   ├── BLYNK_SETUP_GUIDE.md          # Complete Blynk configuration
│   ├── WIRING_GUIDE.md               # Detailed wiring diagrams
│   ├── EDGE_IMPULSE_GUIDE.md         # ML model training
│   ├── DASHBOARD_SIMPLE.md           # Dashboard layout guide
│   ├── QUICK_REFERENCE.md            # One-page cheat sheet
│   └── README_STANDALONE.md          # ESP32-only setup (no sound)
│
├── images/                            # Photos and diagrams
│   ├── wiring-diagram.png
│   ├── dashboard-mobile.png
│   ├── hardware-setup.jpg
│   └── system-architecture.png
│
└── examples/                          # Example configurations
    ├── basic-setup/                   # Minimal working example
    ├── advanced-features/             # With all sensors
    └── testing/                       # Test sketches
```

---

## 🧪 Testing & Calibration

### Initial System Test
```bash
# Upload code and open Serial Monitor
# Expected output:
=== Hentelligence System Starting (Blynk) ===
WiFi Connected!
Current time: 14:32:15
Connected to Blynk!
Blynk values synced!
=== System Ready ===
```

### Servo Calibration
1. Observe servo at startup (should be 0°)
2. Click "Feed Now" in Blynk app
3. Servo should rotate to 180°, pause, return to 0°
4. Adjust `SERVO_CLOSED_ANGLE` and `SERVO_FEEDING_ANGLE` if needed

### Sound Detection Test
1. Make loud noise near Nano 33 BLE microphone
2. Blynk LED should turn red
3. Serial Monitor shows "⚠️ SOUND ANOMALY DETECTED!"
4. Quiet → LED turns off

### Scheduler Test
1. Set Scheduler 1 to current time + 2 minutes
2. Wait for trigger
3. Feeding should start automatically
4. Check Blynk dashboard for status updates

**Full testing procedures in [QUICK_REFERENCE.md](docs/QUICK_REFERENCE.md)**

---

## 🔧 Troubleshooting

### WiFi Connection Issues
**Symptom**: ESP32 stuck at "Connecting to WiFi..."
- Verify SSID and password are correct
- Use 2.4GHz WiFi (ESP32 doesn't support 5GHz)
- Move closer to router
- Check for MAC address filtering

### Blynk Connection Failed
**Symptom**: "Not connected to Blynk"
- Verify Auth Token is correct
- Check Template ID and Name
- Ensure internet connection is working
- Try regenerating Auth Token in Blynk app

### Servo Not Moving
**Symptom**: No servo movement during feeding
- Check signal wire connection (GPIO 18)
- Verify external power supply (5V 2A minimum)
- Test servo with separate sketch
- Measure PWM signal with oscilloscope

### Relay Inverted
**Symptom**: Lights opposite of expected
- Code already uses inverted logic for active-low relays
- If still wrong, check relay module type (active-high vs active-low)

### Sound Detection Not Working
**Symptom**: No anomaly alerts
- Verify common ground between Nano and ESP32
- Check GPIO 21 connection
- Test with multimeter (should see 3.3V when anomaly)
- Upload test sketch to Nano 33 BLE

**Complete troubleshooting guide in [BLYNK_SETUP_GUIDE.md](docs/BLYNK_SETUP_GUIDE.md)**

---

## 📚 Documentation

| Document | Description |
|----------|-------------|
| [BLYNK_SETUP_GUIDE.md](docs/BLYNK_SETUP_GUIDE.md) | Complete Blynk configuration guide |
| [WIRING_GUIDE.md](docs/WIRING_GUIDE.md) | Detailed wiring diagrams and connections |
| [EDGE_IMPULSE_GUIDE.md](docs/EDGE_IMPULSE_GUIDE.md) | ML model training instructions |
| [DASHBOARD_SIMPLE.md](docs/DASHBOARD_SIMPLE.md) | Dashboard widget configuration |
| [QUICK_REFERENCE.md](docs/QUICK_REFERENCE.md) | One-page cheat sheet for deployment |
| [README_STANDALONE.md](docs/README_STANDALONE.md) | ESP32-only setup without sound monitoring |

---

## 🎓 How It Works

### Feeding Cycle
1. **Scheduler triggers** at configured time (e.g., 6 AM)
2. **ESP32 receives** schedule event from Blynk
3. **Servo rotates** 180° to open auger
4. **Feed dispenses** for configured duration
5. **Servo returns** to 0° to close auger
6. **Status updates** sent to Blynk dashboard

### Sound Monitoring
1. **Nano 33 BLE** captures audio via built-in microphone
2. **Edge Impulse model** classifies sound (Normal/Anomaly)
3. **Digital signal** sent to ESP32 GPIO 21
   - LOW (0V) = Normal chicken sounds
   - HIGH (3.3V) = Distress/illness detected
4. **ESP32 updates** Blynk LED widget (red alert)
5. **User notified** via Blynk app push notification

### Lighting Control
1. **Time scheduler** checks current time every second
2. **Compare** against ON time (default 6 PM) and OFF time (10 PM)
3. **Relay activates** when within schedule window
4. **Manual override** allows temporary control
5. **Auto-resume** when manual mode disabled

---

## 🛡️ Safety & Best Practices

### Electrical Safety
- ⚠️ **AC Wiring**: Relay connections to mains power must be done by qualified electrician
- 🔌 **Proper Insulation**: All AC connections must be in enclosed junction box
- 🔒 **Grounding**: Ensure proper grounding of all metal enclosures
- 💧 **Water Protection**: Keep electronics away from water sources

### System Reliability
- 🔋 **Backup Power**: Use UPS to prevent schedule loss during power outages
- 📊 **Monitoring**: Check system daily via Blynk app
- 🔄 **Regular Testing**: Test manual feed weekly to verify operation
- 📝 **Log Keeping**: Note feeding times and anomaly alerts

### Livestock Welfare
- 🐔 **Feed Quality**: Ensure feeder dispenses correct amount
- 💡 **Light Levels**: Adjust schedule based on egg production
- 🎤 **Alert Response**: Investigate anomaly alerts promptly
- 🩺 **Veterinary Care**: System alerts don't replace professional diagnosis

---

## 🚧 Roadmap

### Version 1.0 (Current)
- ✅ Automated feeding with 3 schedulers
- ✅ Smart lighting control
- ✅ Sound-based health monitoring
- ✅ Blynk mobile app integration
- ✅ Manual overrides

### Version 1.1 (Planned)
- [ ] Temperature & humidity monitoring
- [ ] Feed level sensor (ultrasonic)
- [ ] Water level monitoring
- [ ] Egg counting system
- [ ] Battery backup status

### Version 2.0 (Future)
- [ ] Solar power integration
- [ ] Multiple coop support
- [ ] Advanced analytics dashboard
- [ ] Historical data logging
- [ ] Computer vision for flock counting
- [ ] Integration with existing farm management software

**Want to contribute? See [CONTRIBUTING.md](CONTRIBUTING.md)**

---

## 🤝 Contributing

We welcome contributions! Here's how you can help:

### Ways to Contribute
- 🐛 Report bugs via [GitHub Issues](https://github.com/yourusername/hentelligence/issues)
- 💡 Suggest features or improvements
- 📖 Improve documentation
- 🧪 Submit test results from your deployment
- 🔧 Fix bugs or add features (Pull Requests welcome!)

### Development Setup
1. Fork the repository
2. Create feature branch: `git checkout -b feature/AmazingFeature`
3. Commit changes: `git commit -m 'Add AmazingFeature'`
4. Push to branch: `git push origin feature/AmazingFeature`
5. Open Pull Request

### Code Style
- Use descriptive variable names
- Comment complex logic
- Follow Arduino naming conventions
- Test on actual hardware before submitting

---

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2026 Hentelligence Project

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

[Full license text in LICENSE file]
```

---

## 👥 Authors & Acknowledgments

### Created By
- **Electrobert** - Initial work and system design
- DOST-CLSU Project Team

### Built With
- [Arduino](https://www.arduino.cc/) - Open-source electronics platform
- [Blynk](https://blynk.io/) - IoT platform for mobile app integration
- [Edge Impulse](https://edgeimpulse.com/) - Machine learning for embedded devices
- [ESP32](https://www.espressif.com/en/products/socs/esp32) - WiFi/BT microcontroller

### Acknowledgments
- Arduino community for extensive library support
- Blynk team for excellent IoT platform
- Edge Impulse for accessible ML tools
- Open-source contributors worldwide

---

## 📞 Support & Contact

### Get Help
- 📖 **Documentation**: Start with [BLYNK_SETUP_GUIDE.md](docs/BLYNK_SETUP_GUIDE.md)
- 💬 **Issues**: [GitHub Issues](https://github.com/yourusername/hentelligence/issues)
- 📧 **Email**: support@hentelligence.com
- 💭 **Discussions**: [GitHub Discussions](https://github.com/yourusername/hentelligence/discussions)

### Community
- Join our Discord server (coming soon)
- Follow updates on Twitter: @hentelligence
- Share your deployment photos with #hentelligence

---

## 📊 Project Stats

![GitHub stars](https://img.shields.io/github/stars/yourusername/hentelligence?style=social)
![GitHub forks](https://img.shields.io/github/forks/yourusername/hentelligence?style=social)
![GitHub watchers](https://img.shields.io/github/watchers/yourusername/hentelligence?style=social)

**Made with ❤️ for sustainable smart farming**

---

<div align="center">

### ⭐ Star this repo if you find it helpful!

[Report Bug](https://github.com/yourusername/hentelligence/issues) • [Request Feature](https://github.com/yourusername/hentelligence/issues) • [Documentation](docs/)

**Hentelligence** - Making poultry farming smarter, one coop at a time 🐔✨

</div>
