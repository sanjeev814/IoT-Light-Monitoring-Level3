
# IoT Light Monitoring - Level 3

## Project Description
This project uses ESP32 and an LDR sensor to monitor light intensity.

The sensor readings are published to an MQTT broker using WiFi.

## Components Used
- ESP32
- LDR Sensor Module
- LED
- 220 Ohm Resistor
- Wokwi Simulator

## Features
- Reads light intensity every 2 seconds.
- Sends readings using MQTT.
- Reconnects when WiFi or MQTT connection is lost.
- Buffers up to 20 readings while offline.
- Sends buffered readings after reconnection.

## MQTT Details
- Broker: broker.hivemq.com
- Port: 1883
- Topic: upstartintern/sanjeev814/level3/light

## Required Library
PubSubClient

## How to Run
1. Open the project in Wokwi.
2. Add the required components and connections.
3. Add PubSubClient library.
4. Start the simulation.
5. Open an MQTT WebSocket client.
6. Connect to broker.hivemq.com on port 8884.
7. Subscribe to the project topic.
8. Observe incoming light sensor readings.

## Offline Buffering
When the network is unavailable, sensor readings are stored temporarily in ESP32 RAM. After reconnection, the buffered readings are published to MQTT.

## Output
Light sensor readings are published as JSON messages.
