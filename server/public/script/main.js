const socket = io.connect();
const slider = document.getElementById('inputSlider');
const connectionState = document.getElementById('connectionState');

slider.addEventListener('input', function () {
    socket.emit('led', { brightness: this.value });
});

socket.on('arduinoConnected', () => displayConnectionState(true));

socket.on('arduinoDisconnected', () => displayConnectionState(false));

socket.on('buttonChanged', displayButtonValue);

socket.on('serverConnected', state => {
    displayConnectionState(state.connected)
    slider.value = state.brightness;
    for (const [id, value] of Object.entries(state.buttons))
        displayButtonValue(id, value);
});

function displayConnectionState(connected) {
    connectionState.textContent = connected
        ? 'Connected.' : 'Connecting...';
}

function displayButtonValue(id, value) {
    document.getElementById(id).textContent = value
        ? 'Pressed' : 'Released';
}