/*
 * Example 5: Timer Interrupt with LED Blinking
 * Hardware: AT89LP51RD2 with LED on P2.0
 * Description: Uses Timer 0 interrupt to blink LED every 1 second
 */

#include <reg51.h>

sbit LED = P2^0;  // LED connected to P2.0

unsigned int interrupt_count = 0;

// Timer 0 ISR (Interrupt Service Routine)
void timer0_isr(void) interrupt 1 {
    // Reload timer for 50ms delay
    TH0 = 0x4C;
    TL0 = 0x00;
    
    interrupt_count++;
    
    // Toggle LED every 1 second (20 × 50ms)
    if(interrupt_count >= 20) {
        LED = ~LED;  // Toggle LED
        interrupt_count = 0;
    }
}

void main(void) {
    // Timer 0 configuration
    TMOD = 0x01;  // Timer 0, Mode 1 (16-bit)
    TH0 = 0x4C;   // Initial load for 50ms
    TL0 = 0x00;
    
    // Interrupt configuration
    EA = 1;   // Enable global interrupts
    ET0 = 1;  // Enable Timer 0 interrupt
    
    TR0 = 1;  // Start Timer 0
    
    // Main loop does nothing - interrupt handles everything
    while(1) {
        // Can do other tasks here
    }
}
