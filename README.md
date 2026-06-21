# EV Safety and Power Management System

## Overview

An IoT-based system developed using ESP32 to monitor battery voltage, prevent overcharging, detect accidents, and provide real-time monitoring through the Blynk platform.

## Features

* Real-time battery voltage monitoring
* Automatic charging cut-off using a relay
* Accident detection using MPU6050
* Temperature and humidity monitoring using DHT22
* Remote monitoring via Blynk

## Hardware Used

* ESP32
* Voltage Sensor
* Relay Module
* MPU6050
* DHT22

## Software Used

* Arduino IDE
* Blynk IoT Platform

## Working

The voltage sensor continuously monitors battery voltage and sends readings to the ESP32. When the voltage reaches a predefined threshold, the ESP32 switches off the relay to stop charging. The MPU6050 detects sudden impacts, while the DHT22 monitors temperature and humidity. All data is displayed on the Blynk dashboard for remote monitoring.

