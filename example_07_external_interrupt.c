/*
 * Example 7: External Interrupt with Button Counter
 * Hardware: AT89LP51RD2 with button on P3.2 (INT0) and 7-segment on P1
 * Description: Counts button presses and displays on 7-segment
 */

#include <reg51.h>

sbit BUTTON = P3^2;  // External interrupt 0 pin

// Seven segment codes
unsigned char code seg_code[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

unsigned char count = 0;

// External Interrupt 0 ISR
void ext0_isr(void) interrupt 0 {
    // Simple debounce delay
    unsigned int i, j;
    for(i = 0; i < 50; i++)
        for(j = 0; j < 100; j++);
    
    // Increment counter
    count++;
    if(count > 9) {
        count = 0;
    }
    
    // Update display
    P1 = seg_code[count];
}

void main(void) {
    P1 = seg_code[0];  // Display 0 initially
    
    // External interrupt configuration
    IT0 = 1;   // Edge triggered (falling edge)
    EA = 1;    // Enable global interrupts
    EX0 = 1;   // Enable External Interrupt 0
    
    while(1) {
        // Main loop
    }
}
