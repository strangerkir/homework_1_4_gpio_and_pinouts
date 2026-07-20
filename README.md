# Buttons Project

A simple PlatformIO project for reading and handling button input on a microcontroller.

## Description

This project shows how to detect button presses, debounce input, and use button state in firmware.

## Features

- Read button input
- Debounce button signals
- Use button state in application logic

## Getting Started

1. Open the project in PlatformIO.
2. Select the correct board and serial port.
3. Build and upload the firmware.

## Notes

Adjust pin assignments and button handling in the source code for your hardware.

## Limitations

- Debounce logic is simple and blocking.
- If button is pressed for too long (longer than the debounce setting), we have a multiple pressings registered, but since each button only enables a particular mode, occasional repeated presses do not change behavior.