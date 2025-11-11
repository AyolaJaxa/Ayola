# 8051 Practical Exam Preparation Guide
## AT89LP51RD2 Development Board

---

## Table of Contents
1. [Hardware Setup Overview](#hardware-setup-overview)
2. [Basic Code Structure](#basic-code-structure)
3. [Seven Segment Display Control](#seven-segment-display-control)
4. [Timer Programming](#timer-programming)
5. [Serial Communication (UART)](#serial-communication-uart)
6. [Interrupts](#interrupts)
7. [Common Exam Patterns](#common-exam-patterns)
8. [Debugging Tips](#debugging-tips)
9. [Oscilloscope Testing](#oscilloscope-testing)

---

## Hardware Setup Overview

### Your Development Board:
- **Microcontroller**: AT89LP51RD2 (8051 compatible)
- **Seven Segment Display**: Connected to Port 1 (P1.0 - P1.7)
- **Crystal Frequency**: Usually 11.0592 MHz (confirm with your board)
- **Tools**: Keil µVision IDE, Termite (Serial Terminal)

### Port 1 Pin Mapping (Seven Segment):
```
P1.0 → Segment A
P1.1 → Segment B
P1.2 → Segment C
P1.3 → Segment D
P1.4 → Segment E
P1.5 → Segment F
P1.6 → Segment G
P1.7 → Decimal Point (DP)
```

### Seven Segment Display Layout:
```
     A
    ---
  F|   |B
    -G-
  E|   |C
    ---
     D   .DP
```

---

## Basic Code Structure

### Minimal Template:
```c
#include <reg51.h>  // 8051 register definitions

void delay(unsigned int time);  // Function prototype

void main(void) {
    // Initialization
    P1 = 0x00;  // Clear Port 1
    
    while(1) {
        // Main loop - your code here
    }
}

// Simple delay function
void delay(unsigned int time) {
    unsigned int i, j;
    for(i = 0; i < time; i++)
        for(j = 0; j < 1275; j++);
}
```

### Important Header Files:
```c
#include <reg51.h>     // Standard 8051 registers
#include <stdio.h>     // For printf (if using serial)
#include <string.h>    // For string operations
```

---

## Seven Segment Display Control

### Common Cathode vs Common Anode:
- **Common Cathode**: Logic 1 = LED ON
- **Common Anode**: Logic 0 = LED ON (inverted)

### Hexadecimal Digit Patterns (Common Cathode):

```c
// Seven segment codes for 0-9 (Common Cathode)
unsigned char code seg_code[] = {
    0x3F,  // 0 → 0011 1111 (A,B,C,D,E,F on)
    0x06,  // 1 → 0000 0110 (B,C on)
    0x5B,  // 2 → 0101 1011 (A,B,D,E,G on)
    0x4F,  // 3 → 0100 1111 (A,B,C,D,G on)
    0x66,  // 4 → 0110 0110 (B,C,F,G on)
    0x6D,  // 5 → 0110 1101 (A,C,D,F,G on)
    0x7D,  // 6 → 0111 1101 (A,C,D,E,F,G on)
    0x07,  // 7 → 0000 0111 (A,B,C on)
    0x7F,  // 8 → 0111 1111 (All segments on)
    0x6F   // 9 → 0110 1111 (A,B,C,D,F,G on)
};

// For Common Anode, invert all bits:
// seg_code[i] = ~seg_code[i];
```

### Example: Display Counter 0-9:
```c
#include <reg51.h>

unsigned char code seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 
                                  0x6D, 0x7D, 0x07, 0x7F, 0x6F};

void delay(unsigned int time);

void main(void) {
    unsigned char i;
    
    while(1) {
        for(i = 0; i < 10; i++) {
            P1 = seg_code[i];  // Display digit
            delay(500);         // Wait 500ms
        }
    }
}

void delay(unsigned int time) {
    unsigned int i, j;
    for(i = 0; i < time; i++)
        for(j = 0; j < 1275; j++);
}
```

---

## Timer Programming

### Timer Modes:
- **Mode 0**: 13-bit timer (rarely used)
- **Mode 1**: 16-bit timer (most common)
- **Mode 2**: 8-bit auto-reload
- **Mode 3**: Split timer mode

### Timer Registers:
```c
TMOD  // Timer Mode register
TCON  // Timer Control register
TH0   // Timer 0 High byte
TL0   // Timer 0 Low byte
TH1   // Timer 1 High byte
TL1   // Timer 1 Low byte
```

### TMOD Register Bits:
```
TMOD = 0x01;  // Timer 0, Mode 1 (16-bit)
TMOD = 0x10;  // Timer 1, Mode 1 (16-bit)
TMOD = 0x20;  // Timer 1, Mode 2 (8-bit auto-reload)
```

### Timer 0 Mode 1 Example (1 second delay):
```c
#include <reg51.h>

sbit LED = P2^0;  // Example LED on P2.0

void timer0_delay(void);

void main(void) {
    TMOD = 0x01;  // Timer 0, Mode 1
    
    while(1) {
        LED = ~LED;        // Toggle LED
        timer0_delay();    // 1 second delay
    }
}

void timer0_delay(void) {
    unsigned char i;
    
    // For 11.0592 MHz crystal, 50ms delay per iteration
    for(i = 0; i < 20; i++) {  // 20 × 50ms = 1 second
        TH0 = 0x3C;  // Load high byte
        TL0 = 0xB0;  // Load low byte (65536 - 50000 = 15536 = 0x3CB0)
        TR0 = 1;     // Start timer
        while(TF0 == 0);  // Wait for overflow
        TR0 = 0;     // Stop timer
        TF0 = 0;     // Clear overflow flag
    }
}
```

### Timer Calculation Formula:
```
Timer Value = 65536 - (Delay × Crystal_Freq / 12)

For 50ms delay with 11.0592 MHz:
Timer Value = 65536 - (0.05 × 11059200 / 12)
            = 65536 - 46080
            = 19456 = 0x4C00

Actually: 65536 - 50000 = 15536 = 0x3CB0 (for 50ms at 12MHz)
```

### PWM Using Timer (Mode 2):
```c
#include <reg51.h>

sbit PWM_PIN = P2^0;

void main(void) {
    unsigned char duty_cycle = 128;  // 50% duty cycle (0-255)
    
    TMOD = 0x02;  // Timer 0, Mode 2 (8-bit auto-reload)
    TH0 = 0x00;   // Reload value
    TR0 = 1;      // Start timer
    
    while(1) {
        if(TL0 < duty_cycle)
            PWM_PIN = 1;
        else
            PWM_PIN = 0;
    }
}
```

### Event Counter Example:
```c
#include <reg51.h>

unsigned char code seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 
                                  0x6D, 0x7D, 0x07, 0x7F, 0x6F};

void main(void) {
    unsigned char count = 0;
    
    TMOD = 0x06;  // Timer 0, Mode 2, Counter mode
    TH0 = 0x00;   // Initialize
    TL0 = 0x00;
    TR0 = 1;      // Start counter
    
    while(1) {
        count = TL0 % 10;  // Get count (0-9)
        P1 = seg_code[count];
    }
}
```

---

## Serial Communication (UART)

### UART Registers:
```c
SCON  // Serial Control register
SBUF  // Serial Buffer (read/write)
PCON  // Power Control (for baud rate doubling)
```

### SCON Register:
```
SCON = 0x50;  // Mode 1, 8-bit UART, REN enabled
// Bit 7 (SM0) = 0
// Bit 6 (SM1) = 1  → Mode 1
// Bit 5 (SM2) = 0
// Bit 4 (REN) = 1  → Enable receiver
```

### Baud Rate Configuration (9600 baud):
```c
#include <reg51.h>

void uart_init(void) {
    TMOD = 0x20;  // Timer 1, Mode 2 (8-bit auto-reload)
    TH1 = 0xFD;   // 9600 baud rate at 11.0592 MHz
    SCON = 0x50;  // Mode 1, 8-bit UART, REN enabled
    TR1 = 1;      // Start Timer 1
}

void uart_send_char(char c) {
    SBUF = c;           // Load data to buffer
    while(TI == 0);     // Wait for transmission complete
    TI = 0;             // Clear flag
}

char uart_receive_char(void) {
    while(RI == 0);     // Wait for data
    RI = 0;             // Clear flag
    return SBUF;        // Return received data
}

void uart_send_string(char *str) {
    while(*str) {
        uart_send_char(*str++);
    }
}
```

### Baud Rate Values (11.0592 MHz):
```c
// TH1 values for different baud rates:
// 9600   → TH1 = 0xFD (253)
// 4800   → TH1 = 0xFA (250)
// 2400   → TH1 = 0xF4 (244)
// 1200   → TH1 = 0xE8 (232)
```

### Complete UART Example:
```c
#include <reg51.h>
#include <stdio.h>

void uart_init(void);
void uart_send_char(char c);
char uart_receive_char(void);
void uart_send_string(char *str);

void main(void) {
    char received;
    
    uart_init();
    uart_send_string("System Ready\r\n");
    
    while(1) {
        received = uart_receive_char();
        uart_send_string("You sent: ");
        uart_send_char(received);
        uart_send_string("\r\n");
    }
}

void uart_init(void) {
    TMOD = 0x20;
    TH1 = 0xFD;
    SCON = 0x50;
    TR1 = 1;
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
```

---

## Interrupts

### Interrupt Types:
- **INT0** (External 0) - P3.2
- **INT1** (External 1) - P3.3
- **Timer 0** - TF0
- **Timer 1** - TF1
- **Serial** - RI/TI

### Interrupt Registers:
```c
IE   // Interrupt Enable
IP   // Interrupt Priority
```

### IE Register Bits:
```c
EA   = 1;  // Enable all interrupts (bit 7)
ES   = 1;  // Enable serial interrupt (bit 4)
ET1  = 1;  // Enable Timer 1 interrupt (bit 3)
EX1  = 1;  // Enable External 1 interrupt (bit 2)
ET0  = 1;  // Enable Timer 0 interrupt (bit 1)
EX0  = 1;  // Enable External 0 interrupt (bit 0)

// Or use: IE = 0x81; (EA and EX0)
```

### Timer Interrupt Example:
```c
#include <reg51.h>

sbit LED = P2^0;
unsigned int count = 0;

void timer0_isr(void) interrupt 1 {  // Timer 0 interrupt vector
    TH0 = 0x3C;  // Reload high byte
    TL0 = 0xB0;  // Reload low byte
    
    count++;
    if(count >= 20) {  // 20 × 50ms = 1 second
        LED = ~LED;
        count = 0;
    }
}

void main(void) {
    TMOD = 0x01;  // Timer 0, Mode 1
    TH0 = 0x3C;
    TL0 = 0xB0;
    
    EA = 1;       // Enable global interrupts
    ET0 = 1;      // Enable Timer 0 interrupt
    TR0 = 1;      // Start timer
    
    while(1) {
        // Main loop can do other tasks
    }
}
```

### Interrupt Vector Table:
```c
// interrupt 0  → External 0 (0x0003)
// interrupt 1  → Timer 0    (0x000B)
// interrupt 2  → External 1 (0x0013)
// interrupt 3  → Timer 1    (0x001B)
// interrupt 4  → Serial     (0x0023)
```

### External Interrupt Example:
```c
#include <reg51.h>

sbit BUTTON = P3^2;  // INT0 pin
sbit LED = P2^0;

void ext0_isr(void) interrupt 0 {  // External 0 interrupt
    LED = ~LED;  // Toggle LED
}

void main(void) {
    IT0 = 1;   // Edge triggered (falling edge)
    EA = 1;    // Enable global interrupts
    EX0 = 1;   // Enable External 0 interrupt
    
    while(1) {
        // Main loop
    }
}
```

### Serial Interrupt Example:
```c
#include <reg51.h>

char received_data;
bit data_ready = 0;

void serial_isr(void) interrupt 4 {
    if(RI) {
        RI = 0;
        received_data = SBUF;
        data_ready = 1;
    }
    if(TI) {
        TI = 0;
    }
}

void main(void) {
    TMOD = 0x20;
    TH1 = 0xFD;
    SCON = 0x50;
    TR1 = 1;
    
    EA = 1;   // Enable global interrupts
    ES = 1;   // Enable serial interrupt
    
    while(1) {
        if(data_ready) {
            // Process received data
            SBUF = received_data;  // Echo back
            data_ready = 0;
        }
    }
}
```

---

## Common Exam Patterns

### Pattern 1: Counter with Seven Segment Display
```c
#include <reg51.h>

unsigned char code seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 
                                  0x6D, 0x7D, 0x07, 0x7F, 0x6F};
void delay(unsigned int time);

void main(void) {
    unsigned char i;
    while(1) {
        for(i = 0; i < 10; i++) {
            P1 = seg_code[i];
            delay(1000);
        }
    }
}

void delay(unsigned int time) {
    unsigned int i, j;
    for(i = 0; i < time; i++)
        for(j = 0; j < 1275; j++);
}
```

### Pattern 2: UART Echo with Display
```c
#include <reg51.h>

unsigned char code seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 
                                  0x6D, 0x7D, 0x07, 0x7F, 0x6F};

void uart_init(void);
void uart_send_char(char c);
char uart_receive_char(void);

void main(void) {
    char received;
    
    uart_init();
    
    while(1) {
        received = uart_receive_char();
        uart_send_char(received);  // Echo
        
        if(received >= '0' && received <= '9') {
            P1 = seg_code[received - '0'];  // Display on 7-seg
        }
    }
}

void uart_init(void) {
    TMOD = 0x20;
    TH1 = 0xFD;
    SCON = 0x50;
    TR1 = 1;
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
```

### Pattern 3: Timer-Based Blinking with Interrupt
```c
#include <reg51.h>

sbit LED = P2^0;
unsigned int count = 0;

void timer0_isr(void) interrupt 1 {
    TH0 = 0x3C;
    TL0 = 0xB0;
    count++;
    if(count >= 20) {
        LED = ~LED;
        count = 0;
    }
}

void main(void) {
    TMOD = 0x01;
    TH0 = 0x3C;
    TL0 = 0xB0;
    EA = 1;
    ET0 = 1;
    TR0 = 1;
    
    while(1);
}
```

### Pattern 4: Button Press Counter
```c
#include <reg51.h>

sbit BUTTON = P3^2;
unsigned char code seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 
                                  0x6D, 0x7D, 0x07, 0x7F, 0x6F};
unsigned char count = 0;

void delay(unsigned int time);

void main(void) {
    P1 = seg_code[0];
    
    while(1) {
        if(BUTTON == 0) {  // Button pressed (active low)
            delay(20);     // Debounce
            if(BUTTON == 0) {
                count++;
                if(count > 9) count = 0;
                P1 = seg_code[count];
                while(BUTTON == 0);  // Wait for release
            }
        }
    }
}

void delay(unsigned int time) {
    unsigned int i, j;
    for(i = 0; i < time; i++)
        for(j = 0; j < 1275; j++);
}
```

---

## Debugging Tips

### Common Issues:

1. **Seven Segment Not Displaying**
   - Check if Common Anode/Cathode (invert codes if needed)
   - Verify port connections
   - Test with P1 = 0xFF; (all on) or P1 = 0x00; (all off)

2. **Timer Not Working**
   - Verify crystal frequency
   - Check timer calculations
   - Ensure TR0/TR1 is set to 1
   - Clear TF0/TF1 flags

3. **UART Not Communicating**
   - Check baud rate settings in both Keil and Termite
   - Verify TH1 value for your crystal frequency
   - Ensure TR1 = 1
   - Check TX/RX connections

4. **Interrupts Not Triggering**
   - Enable EA (global interrupt enable)
   - Enable specific interrupt (EX0, ET0, etc.)
   - Check interrupt vector number
   - Verify ISR syntax: `void isr_name(void) interrupt N`

### Testing Steps:

1. **Compile in Keil**
   - Check for errors/warnings
   - Build target (F7)
   - Generate HEX file

2. **Program Microcontroller**
   - Load HEX file to programmer
   - Flash to AT89LP51RD2
   - Verify programming success

3. **Visual Testing**
   - Check seven segment display
   - Verify LED behavior
   - Test button inputs

4. **Serial Testing (Termite)**
   - Set correct COM port
   - Set baud rate (9600)
   - Set 8-N-1 (8 data bits, No parity, 1 stop bit)
   - Test send/receive

5. **Oscilloscope Testing**
   - Probe timer output pins
   - Verify frequency/duty cycle
   - Check PWM signals
   - Measure pulse widths

---

## Oscilloscope Testing

### What to Measure:

1. **Timer Output**
   - Connect probe to output pin (e.g., P2.0)
   - Measure frequency: Should match your timer calculation
   - Measure duty cycle for PWM

2. **Serial Communication**
   - Probe TX pin (P3.1)
   - Set scope to single trigger
   - Verify baud rate timing
   - Check start/stop bits

3. **Pulse Width**
   - Use cursor measurements
   - Verify ON time and OFF time
   - Calculate frequency = 1 / Period

### Oscilloscope Settings:
- **Time/Div**: Adjust to see 2-3 complete cycles
- **Voltage/Div**: Set to 1V or 2V (for 5V logic)
- **Trigger**: Edge trigger, rising or falling
- **Coupling**: DC coupling

### Example Measurements:
```
For 1 kHz square wave:
- Period = 1ms
- Frequency = 1000 Hz
- 50% duty cycle: ON = 0.5ms, OFF = 0.5ms

For 9600 baud UART:
- Bit time = 1/9600 = 104 µs
- Start bit + 8 data bits + stop bit = 10 bits
- Frame time ≈ 1.04 ms
```

---

## Quick Reference Card

### Port Definitions:
```c
P0, P1, P2, P3  // 8-bit ports
sbit LED = P2^0;  // Bit-addressable
```

### Timer Setup:
```c
TMOD = 0x01;  // Timer 0, Mode 1
TH0 = 0x3C; TL0 = 0xB0;  // Load value
TR0 = 1;  // Start
while(TF0 == 0);  // Wait
TF0 = 0;  // Clear flag
```

### UART Setup:
```c
TMOD = 0x20; TH1 = 0xFD;  // 9600 baud
SCON = 0x50; TR1 = 1;
SBUF = 'A';  // Send
while(TI == 0); TI = 0;
```

### Interrupt Setup:
```c
EA = 1;   // Global enable
ET0 = 1;  // Timer 0 interrupt
void timer0_isr(void) interrupt 1 { }
```

### Seven Segment:
```c
unsigned char code seg[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 
                            0x6D, 0x7D, 0x07, 0x7F, 0x6F};
P1 = seg[5];  // Display '5'
```

---

## Exam Strategy

### Time Management (3 hours):
1. **Read flowchart carefully** (10 min)
2. **Understand base code** (10 min)
3. **Write your code** (60 min)
4. **Compile and fix errors** (20 min)
5. **Program microcontroller** (10 min)
6. **Test functionality** (30 min)
7. **Oscilloscope verification** (20 min)
8. **Buffer time** (20 min)

### Checklist:
- [ ] Understand the flowchart completely
- [ ] Identify required peripherals (Timer/UART/Interrupts)
- [ ] Write initialization code first
- [ ] Implement main logic
- [ ] Add delay functions if needed
- [ ] Compile without errors
- [ ] Program the chip
- [ ] Test on hardware
- [ ] Verify with oscilloscope
- [ ] Document any observations

---

## Good Luck! 🎓

Remember:
- Stay calm and read the flowchart carefully
- Test incrementally (don't write everything at once)
- Use the base code wisely
- Double-check port connections
- Verify crystal frequency
- Keep your code clean and commented
- Test early and often

