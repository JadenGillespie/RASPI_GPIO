# RASPI_GPIO
Contains a bare bones C++ class for safely writing input and output lines on the JARVIS Raspberry Pi 5.

# GPIO C++ Wrapper for libgpiod

A simple C++ class to control GPIO pins using the [libgpiod](https://git.kernel.org/pub/scm/libs/libgpiod/libgpiod.git/) library. This class allows easy configuration and use of GPIO pins for both input and output on Linux systems that expose GPIO through `gpiochipN`.

---

## Features

- Initialize GPIO pins as **input** or **output**.  
- Set output pins **high** or **low**.  
- Read input pin values.  
- Automatically handles GPIO chip and line cleanup in the destructor.  
- Simple C++ interface suitable for small projects and embedded applications.

---

## Requirements

- Linux system with GPIO support via `gpiod`.  
- `libgpiod` installed:
  
```bash
sudo apt install libgpiod-dev
