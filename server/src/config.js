const config = {
    server: {
        host: 'localhost',
        port: 8080,
    },
    arduino: {
        connectionInterval: 100,
        connectionMessage: 'OK',
        port: {
            path: '/dev/ttyACM0',
            baudRate: 9600,
        },
        parser: {
            encoding: 'ascii',
            delimiter: '\r\n'
        },
    },
    defaultState: {
        connected: false,
        brightness: 200,
        buttons: {
            button1: 0,
            button2: 0,
        },
    },
    valueSeparator: ';',
};

module.exports = {
    config
};