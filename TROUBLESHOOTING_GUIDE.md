# AT89LP51RD2 Troubleshooting Guide

## Hardware-Specific Issues

### AT89LP51RD2 Specifications
- **Architecture**: 8051 compatible
- **Flash Memory**: 64KB
- **RAM**: 1024 bytes
- **Operating Voltage**: 2.4V - 3.6V or 4.5V - 5.5V
- **Max Frequency**: 20 MHz
- **Common Crystal**: 11.0592 MHz (for UART compatibility)

---

## Problem 1: Seven Segment Display Issues

### Symptom: All segments OFF
**Possible Causes:**
1. Port not initialized
2. Wrong segment codes
3. Hardware connection issue

**Solutions:**
```c
// Test 1: Turn all segments ON
P1 = 0xFF;  // All segments should light up

// Test 2: Turn all segments OFF
P1 = 0x00;  // All segments should be off

// Test 3: Test individual segments
P1 = 0x01;  // Only segment A
P1 = 0x02;  // Only segment B
// ... and so on
```

### Symptom: Wrong digits displayed
**Possible Causes:**
1. Common Anode vs Common Cathode confusion
2. Segment mapping different

**Solutions:**
```c
// If Common Anode, invert the codes:
unsigned char code seg_code[] = {
    ~0x3F, ~0x06, ~0x5B, ~0x4F, ~0x66, 
    ~0x6D, ~0x7D, ~0x07, ~0x7F, ~0x6F
};

// Or invert when displaying:
P1 = ~seg_code[digit];
```

### Symptom: Segments flickering
**Possible Causes:**
1. Insufficient delay
2. Power supply issue
3. Multiplexing issue (if multiple displays)

**Solutions:**
```c
// Increase delay time
delay_ms(1000);  // 1 second should be stable

// Add capacitor to power supply (hardware fix)
```

---

## Problem 2: Timer Not Working

### Symptom: No delay / Program hangs
**Possible Causes:**
1. Timer not started (TR0/TR1 = 0)
2. Wrong timer mode
3. Incorrect timer values

**Debug Steps:**
```c
// Step 1: Verify timer configuration
TMOD = 0x01;  // Check this is correct
TH0 = 0x4C;   // Check values
TL0 = 0x00;

// Step 2: Ensure timer is started
TR0 = 1;  // CRITICAL!

// Step 3: Add timeout to prevent hanging
unsigned int timeout = 0;
while(TF0 == 0 && timeout < 65000) {
    timeout++;
}
if(timeout >= 65000) {
    // Timer didn't overflow - something wrong
}
```

### Symptom: Delay too fast or too slow
**Possible Causes:**
1. Wrong crystal frequency
2. Incorrect timer calculation

**Solutions:**
```c
// For 11.0592 MHz crystal:
// Timer Value = 65536 - (Delay_in_seconds × 11059200 / 12)

// 50ms delay:
// Timer Value = 65536 - (0.05 × 11059200 / 12)
//             = 65536 - 46080 = 19456 = 0x4C00
TH0 = 0x4C; TL0 = 0x00;

// For 12 MHz crystal:
// 50ms delay:
// Timer Value = 65536 - (0.05 × 12000000 / 12)
//             = 65536 - 50000 = 15536 = 0x3CB0
TH0 = 0x3C; TL0 = 0xB0;
```

### Symptom: Timer works once then stops
**Possible Causes:**
1. Forgot to reload timer values
2. Forgot to clear TF0/TF1 flag

**Solutions:**
```c
// In polling mode:
void timer0_delay(void) {
    TH0 = 0x4C; TL0 = 0x00;  // Load values
    TR0 = 1;                  // Start
    while(TF0 == 0);          // Wait
    TR0 = 0;                  // Stop
    TF0 = 0;                  // CLEAR FLAG!
}

// In interrupt mode:
void timer0_isr(void) interrupt 1 {
    TH0 = 0x4C; TL0 = 0x00;  // RELOAD VALUES!
    // Your code here
}
```

---

## Problem 3: UART Communication Issues

### Symptom: No data received in Termite
**Possible Causes:**
1. Wrong COM port
2. Wrong baud rate
3. Timer 1 not started
4. TX/RX pins swapped

**Debug Steps:**
```c
// Step 1: Verify UART initialization
void uart_init(void) {
    TMOD = 0x20;  // Timer 1, Mode 2
    TH1 = 0xFD;   // 9600 baud at 11.0592 MHz
    SCON = 0x50;  // Mode 1, REN=1
    TR1 = 1;      // START TIMER 1!
}

// Step 2: Test with simple character
void main(void) {
    uart_init();
    while(1) {
        uart_send_char('A');
        delay_ms(1000);
    }
}

// Step 3: Check Termite settings
// COM Port: Check Device Manager
// Baud: 9600
// Data: 8
// Parity: None
// Stop: 1
```

### Symptom: Garbage characters received
**Possible Causes:**
1. Baud rate mismatch
2. Wrong TH1 value for crystal frequency

**Solutions:**
```c
// For 11.0592 MHz crystal:
TH1 = 0xFD;  // 9600 baud
TH1 = 0xFA;  // 4800 baud
TH1 = 0xF4;  // 2400 baud

// For 12 MHz crystal (less accurate):
// Use 11.0592 MHz for UART applications!

// Verify in Termite:
// Baud Rate dropdown must match your code
```

### Symptom: Can send but not receive
**Possible Causes:**
1. REN bit not set
2. RI flag not being cleared
3. Hardware RX connection issue

**Solutions:**
```c
// Ensure REN is set:
SCON = 0x50;  // Bit 4 (REN) = 1

// Proper receive function:
char uart_receive_char(void) {
    while(RI == 0);  // Wait for data
    RI = 0;          // CLEAR FLAG!
    return SBUF;     // Return data
}

// Test loopback (connect TX to RX physically):
void main(void) {
    char received;
    uart_init();
    uart_send_char('T');  // Send 'T'
    received = uart_receive_char();  // Should receive 'T'
    P1 = received;  // Display on port
}
```

---

## Problem 4: Interrupt Issues

### Symptom: ISR never executes
**Possible Causes:**
1. EA not set (global interrupt disable)
2. Specific interrupt not enabled
3. Wrong interrupt vector number
4. Timer/peripheral not started

**Debug Steps:**
```c
// Step 1: Check all enables
EA = 1;   // GLOBAL ENABLE - MUST BE SET!
ET0 = 1;  // Timer 0 interrupt enable
TR0 = 1;  // Timer 0 start

// Step 2: Verify interrupt vector
void timer0_isr(void) interrupt 1 {  // 1 for Timer 0
    // Code here
}

// Interrupt vectors:
// 0 = External 0
// 1 = Timer 0
// 2 = External 1
// 3 = Timer 1
// 4 = Serial

// Step 3: Test with LED toggle
sbit LED = P2^0;
void timer0_isr(void) interrupt 1 {
    TH0 = 0x4C; TL0 = 0x00;
    LED = ~LED;  // Should toggle LED
}
```

### Symptom: ISR executes but code doesn't work
**Possible Causes:**
1. Forgot to reload timer values
2. Not clearing interrupt flags
3. ISR taking too long

**Solutions:**
```c
// Always reload timer in ISR:
void timer0_isr(void) interrupt 1 {
    TH0 = 0x4C; TL0 = 0x00;  // RELOAD!
    
    // Keep ISR short and fast
    // Don't use delays in ISR
    // Don't use printf in ISR
    
    // Use flags for main loop:
    flag = 1;  // Set flag
}

void main(void) {
    // Init code
    while(1) {
        if(flag) {
            flag = 0;
            // Do time-consuming task here
        }
    }
}
```

### Symptom: External interrupt not triggering
**Possible Causes:**
1. Wrong trigger mode (edge vs level)
2. Button bouncing
3. Pull-up resistor missing

**Solutions:**
```c
// Set trigger mode:
IT0 = 1;  // Edge triggered (falling edge)
IT0 = 0;  // Level triggered (low level)

// Add debouncing in ISR:
void ext0_isr(void) interrupt 0 {
    unsigned int i, j;
    // Simple delay for debounce
    for(i = 0; i < 50; i++)
        for(j = 0; j < 100; j++);
    
    // Check if still pressed
    if(P3_2 == 0) {
        // Valid press
        count++;
    }
}
```

---

## Problem 5: Oscilloscope Testing Issues

### Symptom: No signal on oscilloscope
**Possible Causes:**
1. Wrong probe connection
2. Ground not connected
3. Pin not configured as output
4. Code not running

**Solutions:**
```c
// Test with simple toggle:
sbit TEST_PIN = P2^0;

void main(void) {
    while(1) {
        TEST_PIN = 1;
        delay_ms(500);
        TEST_PIN = 0;
        delay_ms(500);
    }
}

// Oscilloscope settings:
// - Connect probe to P2.0
// - Connect ground clip to GND
// - Time/Div: 200ms (to see 1 second cycle)
// - Voltage/Div: 2V
// - Trigger: Edge, Rising
```

### Symptom: Signal too fast/slow to see
**Possible Causes:**
1. Wrong time/div setting
2. Frequency calculation wrong

**Solutions:**
```
For 1 Hz (1 second period):
Time/Div: 200ms (5 divisions = 1 second)

For 1 kHz (1ms period):
Time/Div: 200µs (5 divisions = 1ms)

For 9600 baud UART (104µs per bit):
Time/Div: 20µs (5 divisions = 100µs)

Rule of thumb: Set time/div so 2-3 complete cycles fit on screen
```

### Symptom: Signal looks noisy
**Possible Causes:**
1. Poor ground connection
2. Long probe wires
3. Interference

**Solutions:**
- Use short ground lead on probe
- Keep probe away from power supplies
- Use 10X probe setting for high-frequency signals
- Add 0.1µF capacitor near microcontroller VCC/GND

---

## Problem 6: Programming Issues

### Symptom: Can't program microcontroller
**Possible Causes:**
1. Wrong programmer selected
2. Wrong COM port
3. Chip not detected
4. Power supply issue

**Solutions:**
1. Check programmer connection
2. Verify power supply (5V or 3.3V)
3. Check crystal oscillator is working
4. Try different USB port
5. Reinstall programmer drivers

### Symptom: Program doesn't run after programming
**Possible Causes:**
1. HEX file not generated
2. Wrong target device selected
3. Fuse bits incorrect

**Solutions:**
```
In Keil:
1. Project → Options for Target
2. Output tab → Check "Create HEX File"
3. Device tab → Select AT89LP51RD2
4. Build (F7)
5. Check for 0 errors
6. Verify .hex file created in Objects folder
```

---

## Problem 7: Keil Compilation Errors

### Common Error 1: "undefined symbol"
```c
// ERROR: 'delay_ms' undefined
void main(void) {
    delay_ms(1000);  // Function not declared
}

// FIX: Add function prototype
void delay_ms(unsigned int time);  // Prototype

void main(void) {
    delay_ms(1000);
}

void delay_ms(unsigned int time) {
    // Implementation
}
```

### Common Error 2: "missing ';'"
```c
// ERROR: Missing semicolon
P1 = 0x3F  // Missing ;

// FIX:
P1 = 0x3F;  // Add semicolon
```

### Common Error 3: "type mismatch"
```c
// ERROR: Type mismatch
unsigned char digit = 10.5;  // Can't assign float to char

// FIX:
unsigned char digit = 10;  // Use integer
```

### Common Error 4: "interrupt number expected"
```c
// ERROR: Wrong syntax
void timer0_isr(void) interrupt timer0 {  // Wrong!
}

// FIX: Use interrupt number
void timer0_isr(void) interrupt 1 {  // Correct
}
```

---

## Emergency Test Code

### Test 1: Basic LED Blink (Verify microcontroller works)
```c
#include <reg51.h>

sbit LED = P2^0;

void delay(void) {
    unsigned int i, j;
    for(i = 0; i < 1000; i++)
        for(j = 0; j < 1275; j++);
}

void main(void) {
    while(1) {
        LED = 1;
        delay();
        LED = 0;
        delay();
    }
}
```

### Test 2: Seven Segment Test (Verify display works)
```c
#include <reg51.h>

void main(void) {
    while(1) {
        P1 = 0xFF;  // All ON
    }
}
```

### Test 3: UART Test (Verify serial communication)
```c
#include <reg51.h>

void main(void) {
    TMOD = 0x20;
    TH1 = 0xFD;
    SCON = 0x50;
    TR1 = 1;
    
    while(1) {
        SBUF = 'A';
        while(TI == 0);
        TI = 0;
        
        // Delay
        unsigned int i, j;
        for(i = 0; i < 1000; i++)
            for(j = 0; j < 1275; j++);
    }
}
```

---

## Quick Diagnostic Checklist

### Before Exam:
- [ ] Keil installed and working
- [ ] Termite installed and configured
- [ ] Programmer drivers installed
- [ ] Know your COM port number
- [ ] Crystal frequency confirmed (11.0592 MHz)
- [ ] Seven segment type confirmed (Common Cathode/Anode)

### During Exam:
- [ ] Power LED on development board lit
- [ ] Microcontroller properly seated
- [ ] USB cable connected
- [ ] Oscilloscope powered on and calibrated
- [ ] Termite connected to correct COM port
- [ ] All switches in correct position

### After Programming:
- [ ] HEX file generated successfully
- [ ] Programming completed without errors
- [ ] Reset button pressed after programming
- [ ] Power cycled if necessary
- [ ] Visual inspection of connections

---

## When All Else Fails

1. **Reset everything**: Power off, wait 10 seconds, power on
2. **Try example code**: Use one of the working examples
3. **Check with instructor**: Hardware might be faulty
4. **Swap development board**: If available
5. **Stay calm**: You have time to troubleshoot

---

## Contact Points During Exam

- **Hardware issues**: Ask lab instructor immediately
- **Software issues**: Check this guide first, then ask
- **Oscilloscope issues**: Ask for help with settings
- **Time management**: Keep track, don't spend too long on one issue

---

## Remember

- **Most issues are simple**: Missing semicolon, wrong port, forgot to start timer
- **Test incrementally**: Don't write everything then test
- **Use example code**: Adapt working examples to your needs
- **Read error messages**: Keil tells you exactly what's wrong
- **Check connections**: 90% of hardware issues are loose connections

## You've Got This! 💪

Good luck on your exam tomorrow!
