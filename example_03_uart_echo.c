/*
 * Example 3: UART Echo Program
 * Hardware: AT89LP51RD2
 * Description: Receives characters via UART and echoes them back
 * Baud Rate: 9600
 * Terminal: Use Termite with 9600-8-N-1 settings
 */

#include <reg51.h>

// Function prototypes
void uart_init(void);
void uart_send_char(char c);
char uart_receive_char(void);
void uart_send_string(char *str);

void main(void) {
    char received_char;
    
    uart_init();
    
    // Send welcome message
    uart_send_string("AT89LP51RD2 UART Echo Test\r\n");
    uart_send_string("Type something...\r\n");
    
    while(1) {
        // Wait for character
        received_char = uart_receive_char();
        
        // Echo it back
        uart_send_string("You sent: ");
        uart_send_char(received_char);
        uart_send_string("\r\n");
    }
}

void uart_init(void) {
    // Timer 1 in Mode 2 (8-bit auto-reload) for baud rate generation
    TMOD = 0x20;  // Timer 1, Mode 2
    
    // For 9600 baud at 11.0592 MHz crystal
    TH1 = 0xFD;   // Reload value for 9600 baud
    
    // Serial port in Mode 1 (8-bit UART, variable baud rate)
    SCON = 0x50;  // Mode 1, REN=1 (receiver enabled)
    
    TR1 = 1;      // Start Timer 1
}

void uart_send_char(char c) {
    SBUF = c;           // Load character to buffer
    while(TI == 0);     // Wait for transmission complete
    TI = 0;             // Clear transmission flag
}

char uart_receive_char(void) {
    while(RI == 0);     // Wait for reception complete
    RI = 0;             // Clear reception flag
    return SBUF;        // Return received character
}

void uart_send_string(char *str) {
    while(*str) {
        uart_send_char(*str++);
    }
}
