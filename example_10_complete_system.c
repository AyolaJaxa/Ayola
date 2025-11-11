/*
 * Example 10: Complete System Integration
 * Hardware: AT89LP51RD2 with 7-segment on P1, UART, Timer
 * Description: Combines UART, Timer interrupt, and 7-segment display
 * 
 * Features:
 * - Receives commands via UART
 * - Timer-based counter (0-9)
 * - Manual control via UART
 * - Status feedback via UART
 */

#include <reg51.h>

// Seven segment codes
unsigned char code seg_code[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

unsigned char digit = 0;
unsigned int timer_count = 0;
bit auto_mode = 1;  // Auto counting mode

// Function prototypes
void uart_init(void);
void timer_init(void);
void uart_send_char(char c);
void uart_send_string(char *str);
void process_command(char cmd);

// Timer 0 ISR - Updates display every second
void timer0_isr(void) interrupt 1 {
    TH0 = 0x4C;  // Reload for 50ms
    TL0 = 0x00;
    
    timer_count++;
    
    if(timer_count >= 20 && auto_mode) {  // 1 second elapsed
        digit++;
        if(digit > 9) digit = 0;
        P1 = seg_code[digit];
        timer_count = 0;
    }
}

// Serial ISR - Receives commands
void serial_isr(void) interrupt 4 {
    char received;
    
    if(RI) {
        RI = 0;
        received = SBUF;
        process_command(received);
    }
}

void main(void) {
    P1 = seg_code[0];  // Display 0 initially
    
    uart_init();
    timer_init();
    
    uart_send_string("\r\n=== AT89LP51RD2 System ===\r\n");
    uart_send_string("Commands:\r\n");
    uart_send_string("  0-9: Display digit\r\n");
    uart_send_string("  A: Auto mode\r\n");
    uart_send_string("  M: Manual mode\r\n");
    uart_send_string("  R: Reset counter\r\n");
    uart_send_string("==========================\r\n");
    
    while(1) {
        // Main loop - everything handled by interrupts
    }
}

void uart_init(void) {
    TMOD |= 0x20;  // Timer 1, Mode 2 (don't overwrite Timer 0 config)
    TH1 = 0xFD;    // 9600 baud
    SCON = 0x50;   // Mode 1, REN=1
    TR1 = 1;
    
    EA = 1;   // Enable global interrupts
    ES = 1;   // Enable serial interrupt
}

void timer_init(void) {
    TMOD |= 0x01;  // Timer 0, Mode 1
    TH0 = 0x4C;
    TL0 = 0x00;
    
    ET0 = 1;  // Enable Timer 0 interrupt
    TR0 = 1;  // Start Timer 0
}

void uart_send_char(char c) {
    SBUF = c;
    while(TI == 0);
    TI = 0;
}

void uart_send_string(char *str) {
    while(*str) {
        uart_send_char(*str++);
    }
}

void process_command(char cmd) {
    if(cmd >= '0' && cmd <= '9') {
        // Display specific digit
        digit = cmd - '0';
        P1 = seg_code[digit];
        uart_send_string("Display: ");
        uart_send_char(cmd);
        uart_send_string("\r\n");
    }
    else if(cmd == 'A' || cmd == 'a') {
        // Auto mode
        auto_mode = 1;
        timer_count = 0;
        uart_send_string("Auto mode ON\r\n");
    }
    else if(cmd == 'M' || cmd == 'm') {
        // Manual mode
        auto_mode = 0;
        uart_send_string("Manual mode ON\r\n");
    }
    else if(cmd == 'R' || cmd == 'r') {
        // Reset counter
        digit = 0;
        timer_count = 0;
        P1 = seg_code[0];
        uart_send_string("Counter reset\r\n");
    }
    else {
        uart_send_string("Unknown command\r\n");
    }
}
