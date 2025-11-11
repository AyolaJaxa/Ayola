/*
 * Example 1: Seven Segment Display Counter (0-9)
 * Hardware: AT89LP51RD2 with 7-segment display on P1
 * Description: Counts from 0 to 9 repeatedly with 1 second delay
 */

#include <reg51.h>

// Seven segment codes for digits 0-9 (Common Cathode)
// Bit pattern: DP G F E D C B A
unsigned char code seg_code[] = {
    0x3F,  // 0 → 0011 1111
    0x06,  // 1 → 0000 0110
    0x5B,  // 2 → 0101 1011
    0x4F,  // 3 → 0100 1111
    0x66,  // 4 → 0110 0110
    0x6D,  // 5 → 0110 1101
    0x7D,  // 6 → 0111 1101
    0x07,  // 7 → 0000 0111
    0x7F,  // 8 → 0111 1111
    0x6F   // 9 → 0110 1111
};

// Function prototypes
void delay_ms(unsigned int time);

void main(void) {
    unsigned char digit = 0;
    
    P1 = 0x00;  // Initialize Port 1
    
    while(1) {
        // Display current digit
        P1 = seg_code[digit];
        
        // Wait 1 second
        delay_ms(1000);
        
        // Increment digit (0-9 loop)
        digit++;
        if(digit > 9) {
            digit = 0;
        }
    }
}

// Delay function (approximately 1ms per count at 11.0592 MHz)
void delay_ms(unsigned int time) {
    unsigned int i, j;
    for(i = 0; i < time; i++) {
        for(j = 0; j < 1275; j++);
    }
}
