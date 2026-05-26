# Arduino Control Panel

## Overview

![showcase](examples/showcase.png)

**Arduino Control Panel** is designed to facilitate communication between an
`arduino uno` microcontroller and a `web server` in real time. This project is
structured into two main components: the `server` written in `NodeJS` and the
`microcontroller` written in `C++17` on the `PlatformIO`.

> **Warning** If you use different controller you must change the `board` in the
> [platformio.ini](microcontroller/platformio.ini) file.

## Microcontroller

The [microcontroller](microcontroller) part is responsible for handling hardware
interactions and communicating with the `Node.js` server. It includes several
helper classes for managing different components:

- **Button**
- **Output**
- **Seven Segment Display**
- **Time**
- **Serial Monitor**
- **Proximity Sensor (Mock)**

> **Note** The **proximity sensor** simulates the behavior of a
> `car parking sensor`. The `LED` connected to the microcontroller will blink at
> intervals based on the proximity changes detected by the mock sensor.

## Server

The [server](server) acts as the central hub for communication between the
microcontroller and any connected clients. It uses `socket.io` package to
facilitate real-time data exchange.

## Prerequisites

- [PlatformIO IDE](https://platformio.org/platformio-ide)
- [npm](https://docs.npmjs.com/downloading-and-installing-node-js-and-npm)

## Running

1. Open the `PlatformIO`.

2. Connect your `microcontroller` to your machine using a `USB` cable.

3. Build and upload the project:

```bash
pio run
```

4. Open terminal in [server](server) directory.

5. Install needed packages:

```bash
npm install
```

6. Create a `.env` file (see the [.env.example](server/.env.example)).

7. Start a server:

```bash
npm start
```

## License

This project is licensed under the `MIT` License. See the [LICENSE](LICENSE)
file for details.
