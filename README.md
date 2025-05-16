# arduino_with_node_js

## Overview

The `arduino_with_node_js` project is designed to facilitate communication between an `esp32` microcontroller and a Node.js server using WebSockets. This project is structured into two main components: the server (`NodeJS`) and the microcontroller (`C++` on `PlatformIO`).

> You can use any controller if you modify the `platformio.ini` file.

## Microcontroller

The microcontroller is responsible for handling hardware interactions and communicating with the Node.js server. It includes several helper classes for managing different components:

- **Button**
- **Output**
- **Seven Segment Display**
- **Time**
- **Serial Monitor**
- **Proximity Sensor (Mock)**

> The **proximity sensor** simulates the behavior of a car parking sensor. The LED connected to the microcontroller will blink at intervals based on the proximity changes detected by the mock sensor.

## Server

The Node.js server acts as the central hub for communication between the microcontroller and any connected clients. It uses WebSockets to facilitate real-time data exchange.

**Setup**:

```bash
cd server
npm install
```

**Running**:

```bash
npm start
```
