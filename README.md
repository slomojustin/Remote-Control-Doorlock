# Remote-Control Doorlock Project

A wireless IoT door lock system that enables remote lock/unlock functionality through a web interface. This project integrates an ESP8266 WiFi module with an Arduino microcontroller to control a linear actuator connected to a sliding metal door lock mechanism. Users can securely control the lock from their phone or computer by sending HTTP requests to the ESP8266 web server, which communicates with the Arduino to actuate the physical lock mechanism.

![Door Lock Actuator.jpg](https://prod-files-secure.s3.us-west-2.amazonaws.com/128e6c21-438e-4070-ad66-65fce6b10b76/67b3a794-82a4-4740-813c-cf5c4da3bf41/Door_Lock_Actuator.jpg)

## Key Features
- **Wireless Control**: WiFi-enabled remote access using ESP8266 NodeMCU module
- **Web Interface**: Simple HTML/JavaScript interface with lock/unlock buttons
- **Hardware Integration**: Arduino-controlled linear actuator with L298N H-Bridge motor driver
- **HTTP Communication**: RESTful API for sending lock/unlock commands to the embedded system

## Technology Stack
- **Hardware**: Arduino, ESP8266 NodeMCU, L298N H-Bridge, Linear Actuator, Sliding Door Lock
- **Software**: Arduino C++, HTML/JavaScript, HTTP Protocol
- **Communication**: WiFi (802.11), HTTP Requests

## How It Works
1. User accesses web interface from mobile device or computer
2. Button press sends HTTP request to ESP8266 server
3. ESP8266 processes request and communicates signal to Arduino
4. Arduino controls L298N H-Bridge to drive linear actuator
5. Actuator physically engages/disengages sliding door lock mechanism
