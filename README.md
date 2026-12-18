ESP32-CAM Telegram Motion Alert System

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates an IoT-based motion detection camera using ESP32-CAM, an OV2640 camera module and an HC-SR501 PIR sensor.

When movement is detected, the ESP32-CAM captures a photograph and sends it to a configured Telegram chat through a Telegram bot.

The system connects to an existing Wi-Fi router to access the internet and deliver notifications.

Features

- PIR-based motion detection
- Automatic image capture
- Telegram motion notification
- Captured JPEG photo sent to Telegram
- Wi-Fi connectivity
- Adjustable motion cooldown
- Onboard flash LED indication
- No microSD card required

Hardware Requirements

Component| Quantity
ESP32-CAM AI Thinker| 1
OV2640 Camera| 1
HC-SR501 PIR Sensor| 1
FTDI USB-to-TTL Programmer| 1
Regulated 5V Supply| 1
Jumper Wires| As required

Pin Connections

Component| ESP32-CAM
PIR OUT| GPIO 13
PIR VCC| 5V, if supported
PIR GND| GND
Onboard Flash LED| GPIO 4

Ensure that the PIR output signal does not exceed 3.3V.

FTDI Connections

FTDI| ESP32-CAM
TX| U0R (GPIO 3)
RX| U0T (GPIO 1)
GND| GND
Regulated 5V| 5V

For uploading, connect GPIO0 to GND. Disconnect it after uploading and reset the board.

Software Requirements

- Arduino IDE
- ESP32 board package
- AI Thinker ESP32-CAM board selection
- ESP32 camera driver included with the ESP32 board package

The sketch uses the Arduino Wi-Fi and secure client libraries included with the ESP32 board package.

Telegram Setup

1. Open Telegram.
2. Search for @BotFather.
3. Create a new bot using /newbot.
4. Copy the generated bot token.
5. Open your bot and press Start.
6. Obtain your Telegram chat ID.
7. Enter the bot token and chat ID in the Arduino sketch.

Keep the bot token private. Never commit it to a public repository.

Wi-Fi Configuration

The ESP32-CAM connects to an existing Wi-Fi router.

Configure these values in the sketch:

- Wi-Fi SSID
- Wi-Fi password
- Telegram bot token
- Telegram chat ID

Internet connectivity is required for Telegram notifications.

How to Use

1. Assemble the ESP32-CAM and PIR sensor.
2. Connect the FTDI programmer.
3. Enter your Wi-Fi and Telegram credentials in the sketch.
4. Upload the program using AI Thinker ESP32-CAM board selection.
5. Disconnect GPIO0 from GND and reset the board.
6. Allow the PIR sensor to stabilize.
7. Connect the ESP32-CAM to Wi-Fi.
8. Move in front of the PIR sensor.
9. Receive a Telegram notification with the captured photograph.

Working Principle

1. HC-SR501 detects movement.
2. ESP32-CAM receives a digital signal on GPIO13.
3. OV2640 captures a JPEG image.
4. ESP32 establishes a secure connection to Telegram's API.
5. The image is sent to the configured Telegram chat.
6. The user receives the motion alert and photograph.

Applications

- Educational security camera prototypes
- Workshop monitoring
- Motion-triggered photography
- Remote monitoring demonstrations
- IoT security learning projects

Learning Outcomes

- ESP32-CAM interfacing
- PIR sensor programming
- JPEG image capture
- Wi-Fi connectivity
- HTTPS communication
- Telegram Bot API integration
- Multipart image upload
- Event-based embedded programming

Security and Privacy

- Keep the Telegram bot token private.
- Use a strong Wi-Fi password.
- Do not expose credentials in public repositories.
- Obtain permission before recording people or private spaces.
- This is an educational prototype, not a certified security system.

Project Limitations

- An internet connection is required.
- Telegram delivery depends on network availability and Telegram service availability.
- The PIR sensor detects changes in infrared radiation; it does not identify people.
- A motion cooldown is used to avoid excessive notifications.

Project Information

Project Number: 21
Project Name: ESP32-CAM Telegram Motion Alert System
Controller: ESP32-CAM AI Thinker
Camera: OV2640
Sensor: HC-SR501 PIR
Notification: Telegram Bot
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32-CAM Telegram Motion Alert - Rajan Robotics](ESP32_CAM_Telegram_Motion_Alert.png)
---

Rajan Robotics – Vision to Reality
