import { SerialPort, ReadlineParser } from "serialport";

export default class Arduino {
    #config;
    #port;
    #parser;
    #handlers;

    constructor(config) {
        this.#config = config;
        this.#port = SerialPort;
        this.#parser = ReadlineParser;
        this.#handlers = {
            arduinoDisconnected: null,
            arduinoConnected: null,
            serialData: null,
        };
    }

    onArduinoDisconnected(handler) {
        this.#handlers.arduinoDisconnected = handler;
    }

    onArduinoConnected(handler) {
        this.#handlers.arduinoConnected = handler;
    }

    onSerialData(handler) {
        this.#handlers.serialData = handler;
    }

    serialConnect() {
        this.#createPort();
        this.#createParser();
    }

    serialWrite(...args) {
        this.#port.write(args.join(this.#config.valueSeparator) + "\n");
    }

    #createPort() {
        this.#port = new SerialPort(this.#config.port, (e) => {
            if (e) this.#onArduinoDisconnected(e);
        });
        this.#port.on("error", this.#onArduinoDisconnected.bind(this));
    }

    #onArduinoDisconnected(_e) {
        this.#deletePortAndParser();
        this.#handlers.arduinoDisconnected();
        setTimeout(
            this.serialConnect.bind(this),
            this.#config.connectionInterval,
        );
    }

    #deletePortAndParser() {
        this.#parser = null;
        this.#port = null;
    }

    #createParser() {
        this.#parser = this.#port.pipe(new ReadlineParser(this.#config.parser));
        this.#parser.on("data", (data) => {
            if (data === this.#config.connectionMessage)
                this.#handlers.arduinoConnected();
            else this.#handlers.serialData(data);
        });
    }
}
