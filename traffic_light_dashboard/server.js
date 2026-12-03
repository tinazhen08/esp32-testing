const mqtt = require("mqtt");
const express = require("express");
const http = require("http");
const { Server } = require("socket.io");
const path = require("path");

const MQTT_PORT = 1883;
const WEB_PORT = 3000;
const TOPIC = "traffic/status";

const app = express();
const httpServer = http.createServer(app);
const io = new Server(httpServer);

app.use(express.static(path.join(__dirname, "public")));

httpServer.listen(WEB_PORT, () => {
  console.log(`Dashboard running at http://localhost:${WEB_PORT}`);
});

const mqttClient = mqtt.connect(`mqtt://localhost:${MQTT_PORT}`);

mqttClient.on("connect", () => {
  console.log(`Connected to existing MQTT broker on port ${MQTT_PORT}`);
  mqttClient.subscribe(TOPIC);
  console.log(`Listening for ESP32 updates on "${TOPIC}"`);
});

mqttClient.on("message", (topic, message) => {
  const status = message.toString();
  console.log(`[ESP32] ${status}`);
  io.emit("traffic-update", status);
});
