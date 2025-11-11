/*
 * Example 4: UART with Seven Segment Display
 * Hardware: AT89LP51RD2 with 7-segment display on P1
 * Description: Receives digits (0-9) via UART and displays on 7-segment
 * Baud Rate: 9600
 */

#include <reg51.h>

// Seven segment codes
unsigned char code seg_code[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

// Function prototypes
void uart_init(void);
void uart_send_char(char c);
char uart_receive_char(void);
void uart_send_string(char *str);

void main(void) {
    char received;
    unsigned char digit;
    
    P1 = 0x00;  // Initialize display
    uart_init();
    
    uart_send_string("Send digits 0-9 to display\r\n");
    
    while(1) {
        received = uart_receive_char();
        
        // Check if received character is a digit
        if(received >= '0' && received <= '9') {
            digit = received - '0';  // Convert ASCII to number
            P1 = seg_code[digit];    // Display on 7-segment
            
            uart_send_string("Displaying: ");
            uart_send_char(received);
            uart_send_string("\r\n");
        }
        else {
            uart_send_string("Error: Send digits 0-9 only\r\n");
        }
    }
}

void uart_init(void) {
    TMOD = 0x20;  // Timer 1, Mode 2
    TH1 = 0xFD;   // 9600 baud
    SCON = 0x50;  // Mode 1, REN=1
    TR1 = 1;      // Start Timer 1
}

void uart_send_char(char c) {
    SBUF = c;
    while(TI == 0);
    TI = 0;
}

char uart_receive_char(void) {
    while(RI == 0);
    RI = 0;
    return SBUF;
}

void uart_send_string(char *str) {
    while(*str) {
        uart_send_char(*str++);
    }
}
