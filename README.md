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
```


## Implementation Example
See the following Implementation of the GPIO.h class with one output line, and two input lines:

```
#include "GPIO.h" 
#include <unistd.h> //only on UNIX and simialr architectures

#define OUT_LINE1 17
#define IN_LINE1 27
#define IN_LINE2 22
#define OUTPUT 0 
#define INPUT 1
#define BLINKS 20
#define HIGH 1
#define LOW 0
#define WAIT 1


int main (void) { 
    GPIO LED (OUTPUT, OUT_LINE1) ; 
    GPIO TRIGGER (INPUT, IN_LINE1) ; 
    GPIO EXIT (INPUT, IN_LINE2) ;                                                                          

    while(1) { 

        if(TRIGGER.input_read() == HIGH ) { ///if input reads high(1), enter inner loop (blink)

            while(1) {
                LED.output_high() ;///set pin to high voltage (blink) 
                sleep(WAIT) ; 
                LED.output_low() ; ///set pin to low voltage (turn off) 
                sleep(WAIT) ; 

                if(EXIT.input_read() == HIGH) {break ;} ///if input reads high(1), break inner loop (turn off)
                if(EXIT.input_read() == HIGH && TRIGGER.input_read() == HIGH) { exit(0) ;} ///if both read high(1), exit program while on
            }
        }
        if(EXIT.input_read() == HIGH && TRIGGER.input_read() == HIGH) { exit(0) ;} ///if reading high(1) exit program while off
    }

    return 0 ; 
}
```
