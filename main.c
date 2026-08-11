/**
 ******************************************************************************
 * Project : STM32 Bare-Metal UART Command-Line Interface (CLI)
 * File    : main.c
 * Author  : Vasanthavel Jeeva Kumararaja
 * Date    : August 10, 2026
 *
 * Description:
 * Demonstrates a bare-metal command-line interface (CLI) on the STM32F446RE
 * using USART2 for full-duplex serial communication. The UART peripheral is
 * configured entirely through direct register manipulation without using the
 * STM32 HAL UART APIs.
 *
 * GPIOA Pin 2 is configured for Alternate Function 7 (USART2_TX) to transmit
 * serial data, while GPIOA Pin 3 is configured for Alternate Function 7
 * (USART2_RX) to receive user input through the on-board ST-LINK Virtual
 * COM Port.
 *
 * The application implements a simple serial terminal that receives commands,
 * stores them in a fixed-length buffer, parses complete strings using the C
 * standard library, and executes basic LED control commands. UART reception
 * is implemented using a non-blocking polling approach through a reusable
 * UART driver API.
 *
 * Learning Objectives:
 * - Configure USART2 for full-duplex communication using bare-metal programming
 * - Enable GPIOA and USART2 peripheral clocks through the RCC
 * - Configure GPIOA Pins 2 and 3 for Alternate Function 7 (USART2)
 * - Configure the UART baud rate using the Baud Rate Register (BRR)
 * - Enable the USART transmitter and receiver through Control Register 1 (CR1)
 * - Implement reusable UART driver functions for transmit and receive
 * - Poll the TXE and RXNE status flags for UART communication
 * - Build a non-blocking UART receive interface using UART2_CharAvailable()
 * - Store incoming characters in a fixed-length command buffer
 * - Parse user commands using strcmp()
 * - Detect and handle command buffer overflow
 * - Control on-board hardware through serial terminal commands
 * - Design a simple embedded command-line interface (CLI)
 *
 * Supported Commands:
 * - help
 * - led on
 * - led off
 *
 * Current Limitations:
 * - Command processing uses polling instead of UART interrupts
 * - Command buffer is limited to 19 characters
 * - Command editing (Backspace/Delete) is not implemented
 * - Commands are case-sensitive
 * - Command history and auto-completion are not implemented
 * - Blink command is reserved for future interrupt-driven implementation
 *
 * GitHub:
 * github.com/jek327
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "uart.h"
#include "string.h"


void GPIO_init(unsigned int clockEnable, unsigned int ioModeClear, unsigned int ioMode);

int main(void)
{
	// initialize USART2
	UART2_Init();

	// initialize User LED
	GPIO_init(0x00000001, 0x00000C00, 0x00000400);


	// buffer
	char buffer[20];
	int index = 0;
	char c;

	/* Infinite loop */
	while (1)
	{

		// checks whether a char is ready to be read
		if (UART2_CharAvailable())
		{
			// reads the char value into c
			c = UART2_ReadChar();

			// checks buffer overflow
			if (index > 18)
			{
				// will print message and reset index only if user presses enter
				if (c == '\r')
				{
					UART2_WriteString("\r\nToo Many Characters!\r\n");
					index = 0;
				}
				else
				{
					// simply prints character without updating buffer
					UART2_WriteChar(c);
				}
			}
			// checks if user pressed enter
			else if (c == '\r')
			{
				// sets current index to null terminator
				buffer[index] = '\0';

				// checks if stored buffer is 'help'
				if (strcmp(buffer, "help") == 0)
				{

					UART2_WriteString("\r\nAvailable commands: help, led on, led off\r\n");
				}
				else if (strcmp(buffer, "led on") == 0)
				{
					UART2_WriteString("\r\nLED ON\r\n");
					GPIOA->ODR |= 0x00000020;

				}
				else if (strcmp(buffer, "led off") == 0)
				{
					UART2_WriteString("\r\nLED OFF\r\n");
					GPIOA->ODR &= ~(0x00000020);
				}
				else
				{
					UART2_WriteString("\r\nUnknown command. Type 'help'\r\n");
				}
				index = 0;
			}
			else
			{
				buffer[index] = c;
				UART2_WriteChar(c);
				index++;
			}
		}

	}
}

/**
 * unsigned int clockEnable -- address to enable clock
 * unsigned int ioModeClear -- address to clear specified Mode register bits
 * unsigned int ioMode      -- address to set Mode register bits
**/
void GPIO_init(unsigned int clockEnable, unsigned int ioModeClear, unsigned int ioMode)
{
	 // Enables clock register for GPIOA peripheral
	  RCC->AHB1ENR |= clockEnable;

	  // Clears I/O direction mode register
	  GPIOA->MODER &= ~(ioModeClear);

	  // Configures I/O direction mode for Port
	  GPIOA->MODER |= ioMode;
}

/******************************************************************************
 * UART Serial Terminal (macOS)
 * ----------------------------------------------------------------------------
 * 1. Find the Virtual COM Port
 *
 *    ls /dev/cu.usb*
 *
 *    Example Output:
 *    /dev/cu.usbmodem143303
 *
 * ----------------------------------------------------------------------------
 * 2. Connect to the STM32 UART
 *
 *    screen /dev/cu.usbmodem143303 115200
 *
 *    UART Configuration:
 *      - Baud Rate : 115200
 *      - Data Bits : 8
 *      - Parity    : None
 *      - Stop Bits : 1
 *      - Flow Ctrl : None
 *
 * ----------------------------------------------------------------------------
 * 3. Exit Screen
 *
 *    Press:
 *
 *      Ctrl-A
 *      Ctrl-\
 *
 *    Then press:
 *
 *      y
 *
 * ----------------------------------------------------------------------------
 * 4. If "Sorry, could not find a PTY." Appears
 *
 *    List active screen sessions:
 *
 *      screen -ls
 *
 *    Terminate the old session:
 *
 *      screen -S <session-id> -X quit
 *
 *    Example:
 *
 *      screen -S 31395.ttys001.Jeevas-MBP -X quit
 *
 *    Reconnect:
 *
 *      screen /dev/cu.usbmodem143303 115200
 *
 * ----------------------------------------------------------------------------
 * UART Data Path
 *
 *      STM32 USART2
 *            │
 *            ▼
 *         PA2 (TX)
 *            │
 *            ▼
 *      ST-LINK Virtual COM Port
 *            │
 *            ▼
 *           USB
 *            │
 *            ▼
 *   macOS (/dev/cu.usbmodemXXXXX)
 *            │
 *            ▼
 *      Terminal (screen)
 *
 ******************************************************************************/
