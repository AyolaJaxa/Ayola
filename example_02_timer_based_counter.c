/*
 * Example 2: Timer-Based Counter with Seven Segment Display
 * Hardware: AT89LP51RD2 with 7-segment display on P1
 * Description: Uses Timer 0 to create accurate 1-second intervals
 */

#include <reg51.h>

// Seven segment codes for digits 0-9
unsigned char code seg_code[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

unsigned char digit = 0;
unsigned int timer_count = 0;

// Function prototypes
void timer0_init(void);
void timer0_delay_50ms(void);

void main(void) {
    P1 = 0x00;  // Initialize Port 1
    timer0_init();
    
    while(1) {
        // Display current digit
        P1 = seg_code[digit];
        
        // Wait 1 second (20 × 50ms)
        timer_count = 0;
        while(timer_count < 20) {
            timer0_delay_50ms();
            timer_count++;
        }
        
        // Increment digit
        digit++;
        if(digit > 9) {
            digit = 0;
        }
    }
}

void timer0_init(void) {
    TMOD = 0x01;  // Timer 0, Mode 1 (16-bit)
}

void timer0_delay_50ms(void) {
    // For 11.0592 MHz crystal: 50ms delay
    // Timer value = 65536 - (50ms × 11.0592MHz / 12)
    // Timer value = 65536 - 46080 = 19456 = 0x4C00
    
    TH0 = 0x4C;  // Load high byte
    TL0 = 0x00;  // Load low byte
    TR0 = 1;     // Start timer
    
    while(TF0 == 0);  // Wait for overflow
    
    TR0 = 0;  // Stop timer
    TF0 = 0;  // Clear overflow flag
}
