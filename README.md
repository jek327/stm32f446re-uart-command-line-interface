# STM32 Bare-Metal UART Command-Line Interface (CLI)

A bare-metal UART Command-Line Interface (CLI) for the STM32F446RE developed entirely through direct register manipulation without using the STM32 HAL.

This project extends a basic UART driver into an interactive serial terminal capable of receiving, parsing, and executing user commands from a host computer over the ST-LINK Virtual COM Port.

---

## Features

- Bare-metal USART2 configuration
- Full-duplex UART communication (TX/RX)
- Polling-based UART driver
- Non-blocking UART receive interface
- Fixed-length command buffer
- Command parsing using `strcmp()`
- Command buffer overflow protection
- Echoes user input
- Controls the onboard LED through terminal commands
- Modular UART driver implementation

---

## Hardware

- STM32 Nucleo-F446RE
- STM32F446RE MCU
- ST-LINK Virtual COM Port
- USB connection to host computer

---

## Software

- STM32CubeIDE
- Embedded C
- CMSIS Register Definitions
- macOS Terminal (`screen`)

---

## UART Configuration

| Parameter | Value |
|-----------|------:|
| Peripheral | USART2 |
| Baud Rate | 115200 |
| Data Bits | 8 |
| Stop Bits | 1 |
| Parity | None |
| Flow Control | None |

---

## GPIO Configuration

| Pin | Function |
|------|----------|
| PA2 | USART2_TX |
| PA3 | USART2_RX |
| PA5 | User LED |

---

## Driver Architecture

```
Application
     │
     ▼
UART Driver
     │
     ▼
USART2 Registers
```

The UART driver provides the following reusable interface:

```c
void UART2_Init(void);

void UART2_WriteChar(char c);

void UART2_WriteString(const char *message);

char UART2_ReadChar(void);

int UART2_CharAvailable(void);
```

---

## Supported Commands

```
help
```

Displays available commands.

```
led on
```

Turns the onboard LED on.

```
led off
```

Turns the onboard LED off.

---

## CLI Design

The application continuously checks for received UART data using a non-blocking polling interface.

```
while (1)
{
    if (UART2_CharAvailable())
    {
        char c = UART2_ReadChar();

        ...
    }
}
```

Incoming characters are stored inside a fixed-size command buffer until the Enter key is received.

The completed string is then parsed using the C Standard Library:

```c
strcmp(buffer, "help")
```

---

## Buffer Management

- Maximum command length: **19 characters**
- Automatic null termination
- Buffer overflow detection
- Unknown command detection

---

## Current Limitations

- Polling-based UART communication
- No UART interrupts
- No DMA support
- Commands are case-sensitive
- No Backspace/Delete support
- No command history
- No auto-complete
- Blink command reserved for future implementation

---

## macOS Serial Terminal

Find the serial device:

```bash
ls /dev/cu.usb*
```

Example:

```bash
/dev/cu.usbmodem143303
```

Connect using `screen`:

```bash
screen /dev/cu.usbmodem143303 115200
```

Exit:

```
Ctrl-A
Ctrl-\
y
```

If a previous session is still active:

```bash
screen -ls
```

Terminate it:

```bash
screen -S <session-id> -X quit
```

---

## Project Structure

```
Core/
│
├── main.c
├── uart.c
├── uart.h
├── main.h
└── stm32f446xx.h
```

---

## Skills Demonstrated

- Bare-metal embedded programming
- STM32 peripheral configuration
- Register-level programming
- UART communication
- GPIO control
- Fixed-length buffer management
- Command-line interface (CLI) design
- Driver abstraction
- Non-blocking polling
- Embedded software architecture

---

## Future Improvements

- Interrupt-driven SysTick scheduler
- Non-blocking LED blinking
- UART receive interrupts
- Command history
- Backspace support
- Additional CLI commands
- Software timers
- Cooperative task scheduler

---

## Author

**Vasanthavel Jeeva Kumararaja**

GitHub: https://github.com/jek327
