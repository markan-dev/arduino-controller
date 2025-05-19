import dotenv from "dotenv";

dotenv.config();

const requiredEnvVariables = ["SERVER_HOST", "SERVER_PORT"];

requiredEnvVariables.forEach((key) => {
    if (process.env[key] == null) {
        throw new Error(`Missing required environment variable: ${key}`);
    }
});

const config = {
    server: {
        host: process.env.SERVER_HOST,
        port: process.env.SERVER_PORT,
    },
    arduino: {
        connectionInterval: 100,
        connectionMessage: "OK",
        port: {
            path: "/dev/ttyACM0",
            baudRate: 9600,
        },
        parser: {
            encoding: "ascii",
            delimiter: "\r\n",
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
    valueSeparator: ";",
};

export default config;
