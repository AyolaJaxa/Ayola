/*
 * Example 6: Timer Interrupt with Seven Segment Counter
 * Hardware: AT89LP51RD2 with 7-segment display on P1
 * Description: Counts 0-9 every second using timer interrupt
 */

#include <reg51.h>

// Seven segment codes
unsigned char code seg_code[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

unsigned char digit = 0;
unsigned int interrupt_count = 0;

// Timer 0 ISR
void timer0_isr(void) interrupt 1 {
    // Reload timer for 50ms delay
    TH0 = 0x4C;
    TL0 = 0x00;
    
    interrupt_count++;
    
    // Update display every 1 second (20 × 50ms)
    if(interrupt_count >= 20) {
        P1 = seg_code[digit];  // Display current digit
        
        digit++;
        if(digit > 9) {
            digit = 0;
        }
        
        interrupt_count = 0;
    }
}

void main(void) {
    P1 = 0x00;  // Initialize display
    
    // Timer 0 configuration
    TMOD = 0x01;  // Timer 0, Mode 1
    TH0 = 0x4C;
    TL0 = 0x00;
    
    // Interrupt configuration
    EA = 1;   // Enable global interrupts
    ET0 = 1;  // Enable Timer 0 interrupt
    
    TR0 = 1;  // Start Timer 0
    
    while(1) {
        // Main loop free for other tasks
    }
}
