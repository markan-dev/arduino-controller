const { Arduino } = require('./arduino');
const { config } = require('./config');
const { Server } = require('socket.io');
const express = require('express');
const http = require('http');

const app = express();
const server = http.createServer(app);
const io = new Server(server);
const arduino = new Arduino(config.arduino);
const state = config.defaultState;

app.use(express.static('./public'));

server.listen(config.server.port, config.server.host, () => {
    console.log(
        `Server started at `
        + `http://${config.server.host}:${config.server.port}`);
});

io.on('connection', socket => {
    socket.emit('serverConnected', state);
    onServerConnection(socket);
});

function onServerConnection(socket) {
    socket.on('led', (new_state) => {
        state.brightness = new_state.brightness;
        if (state.connected)
            arduino.serialWrite(new_state.brightness);
    });
}

arduino.onArduinoDisconnected(() => {
    state.connected = false;
    io.sockets.emit('arduinoDisconnected');
});

arduino.onArduinoConnected(() => {
    state.connected = true;
    arduino.serialWrite(state.brightness);
    io.sockets.emit('arduinoConnected');
});

arduino.onSerialData(data => {
    const [id, text_value] = data.split(config.valueSeparator);
    const value = parseInt(text_value);
    state.buttons[id] = value;
    io.sockets.emit('buttonChanged', id, value);
});

arduino.serialConnect();