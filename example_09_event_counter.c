/*
 * Example 9: External Event Counter
 * Hardware: AT89LP51RD2 with 7-segment on P1, pulses on T0 (P3.4)
 * Description: Counts external pulses and displays count on 7-segment
 */

#include <reg51.h>

// Seven segment codes
unsigned char code seg_code[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

void main(void) {
    unsigned char count = 0;
    unsigned char prev_count = 0;
    
    P1 = seg_code[0];  // Display 0 initially
    
    // Configure Timer 0 as counter (Mode 2, 8-bit auto-reload)
    TMOD = 0x06;  // Counter mode, Mode 2
    TH0 = 0x00;   // Reload value
    TL0 = 0x00;   // Initial value
    TR0 = 1;      // Start counter
    
    while(1) {
        count = TL0 % 10;  // Get count (0-9)
        
        // Update display only when count changes
        if(count != prev_count) {
            P1 = seg_code[count];
            prev_count = count;
        }
    }
}

/*
 * To test:
 * 1. Connect pulse generator to P3.4 (T0 pin)
 * 2. Generate pulses (square wave)
 * 3. Display will show count of pulses (0-9)
 * 4. Verify on oscilloscope
 */
