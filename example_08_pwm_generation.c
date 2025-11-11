/*
 * Example 8: PWM Generation using Timer
 * Hardware: AT89LP51RD2 with output on P2.0
 * Description: Generates PWM signal with variable duty cycle
 * Use oscilloscope to verify PWM signal
 */

#include <reg51.h>

sbit PWM_OUT = P2^0;

unsigned char duty_cycle = 128;  // 50% duty cycle (0-255)

void main(void) {
    // Timer 0 in Mode 2 (8-bit auto-reload)
    TMOD = 0x02;
    TH0 = 0x00;  // Reload value
    TL0 = 0x00;  // Initial value
    TR0 = 1;     // Start timer
    
    while(1) {
        // Generate PWM by comparing timer value with duty cycle
        if(TL0 < duty_cycle) {
            PWM_OUT = 1;  // High
        }
        else {
            PWM_OUT = 0;  // Low
        }
        
        // Optional: Change duty cycle dynamically
        // duty_cycle can be modified here
    }
}

/*
 * To test on oscilloscope:
 * 1. Connect probe to P2.0
 * 2. Set time/div to see complete cycles
 * 3. Measure duty cycle using cursor
 * 4. For 50% duty cycle, ON time = OFF time
 */
