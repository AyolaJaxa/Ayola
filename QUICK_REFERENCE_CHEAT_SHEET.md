# 8051 Quick Reference Cheat Sheet

## Essential Register Values

### Seven Segment Display (Common Cathode)
```c
0x3F → 0    0x06 → 1    0x5B → 2    0x4F → 3    0x66 → 4
0x6D → 5    0x7D → 6    0x07 → 7    0x7F → 8    0x6F → 9
```

### Timer Configuration
```c
TMOD = 0x01;  // Timer 0, Mode 1 (16-bit)
TMOD = 0x10;  // Timer 1, Mode 1 (16-bit)
TMOD = 0x20;  // Timer 1, Mode 2 (8-bit auto-reload, for UART)
TMOD = 0x06;  // Timer 0, Mode 2, Counter mode
```

### Timer Values (11.0592 MHz)
```c
// 50ms delay:  TH0 = 0x4C; TL0 = 0x00;
// 10ms delay:  TH0 = 0xDC; TL0 = 0x00;
// 1ms delay:   TH0 = 0xFC; TL0 = 0x66;
```

### UART Configuration (9600 baud)
```c
TMOD = 0x20;  // Timer 1, Mode 2
TH1 = 0xFD;   // 9600 baud at 11.0592 MHz
SCON = 0x50;  // Mode 1, 8-bit UART, REN=1
TR1 = 1;      // Start Timer 1
```

### Interrupt Enable
```c
EA = 1;   // Global interrupt enable (MUST be set)
ET0 = 1;  // Timer 0 interrupt
ET1 = 1;  // Timer 1 interrupt
EX0 = 1;  // External 0 interrupt
EX1 = 1;  // External 1 interrupt
ES = 1;   // Serial interrupt
```

### Interrupt Vectors
```c
void ext0_isr(void) interrupt 0 { }  // External 0
void timer0_isr(void) interrupt 1 { }  // Timer 0
void ext1_isr(void) interrupt 2 { }  // External 1
void timer1_isr(void) interrupt 3 { }  // Timer 1
void serial_isr(void) interrupt 4 { }  // Serial
```

---

## Common Code Patterns

### Pattern 1: Basic Seven Segment Display
```c
#include <reg51.h>
unsigned char code seg[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
void main(void) {
    P1 = seg[5];  // Display '5'
    while(1);
}
```

### Pattern 2: Timer Delay
```c
void timer0_delay_50ms(void) {
    TMOD = 0x01;
    TH0 = 0x4C; TL0 = 0x00;
    TR0 = 1;
    while(TF0 == 0);
    TR0 = 0; TF0 = 0;
}
```

### Pattern 3: UART Send
```c
void uart_send_char(char c) {
    SBUF = c;
    while(TI == 0);
    TI = 0;
}
```

### Pattern 4: UART Receive
```c
char uart_receive_char(void) {
    while(RI == 0);
    RI = 0;
    return SBUF;
}
```

### Pattern 5: Timer Interrupt
```c
void timer0_isr(void) interrupt 1 {
    TH0 = 0x4C; TL0 = 0x00;  // Reload
    // Your code here
}

void main(void) {
    TMOD = 0x01;
    TH0 = 0x4C; TL0 = 0x00;
    EA = 1; ET0 = 1; TR0 = 1;
    while(1);
}
```

---

## Flowchart to Code Translation

### IF-ELSE Statement
```
Flowchart: Decision Diamond
Code:
if(condition) {
    // True path
} else {
    // False path
}
```

### LOOP
```
Flowchart: Loop back arrow
Code:
while(1) {
    // Repeat forever
}

for(i = 0; i < 10; i++) {
    // Repeat 10 times
}
```

### DELAY
```
Flowchart: "Delay X seconds"
Code:
delay_ms(X * 1000);
// OR
timer0_delay_50ms();  // Call multiple times
```

### INPUT/OUTPUT
```
Flowchart: "Read from UART"
Code:
received = uart_receive_char();

Flowchart: "Send to UART"
Code:
uart_send_char('A');

Flowchart: "Display on 7-segment"
Code:
P1 = seg_code[digit];
```

### COUNTER
```
Flowchart: "Increment counter"
Code:
count++;
if(count > 9) count = 0;
```

---

## Common Mistakes & Fixes

### Mistake 1: Seven Segment Not Working
```c
// WRONG: Using wrong codes
P1 = 0x01;  // Random value

// CORRECT: Use proper segment codes
unsigned char code seg[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
P1 = seg[5];
```

### Mistake 2: Timer Not Delaying
```c
// WRONG: Forgot to start timer
TMOD = 0x01;
TH0 = 0x4C; TL0 = 0x00;
while(TF0 == 0);  // Will hang forever!

// CORRECT: Start timer first
TMOD = 0x01;
TH0 = 0x4C; TL0 = 0x00;
TR0 = 1;  // START TIMER!
while(TF0 == 0);
TR0 = 0; TF0 = 0;
```

### Mistake 3: UART Not Working
```c
// WRONG: Forgot to start Timer 1
TMOD = 0x20;
TH1 = 0xFD;
SCON = 0x50;
// Missing TR1 = 1;

// CORRECT: Start Timer 1
TMOD = 0x20;
TH1 = 0xFD;
SCON = 0x50;
TR1 = 1;  // START TIMER 1!
```

### Mistake 4: Interrupt Not Triggering
```c
// WRONG: Forgot global enable
ET0 = 1;  // Only enabled Timer 0
TR0 = 1;

// CORRECT: Enable global interrupts
EA = 1;   // MUST ENABLE THIS!
ET0 = 1;
TR0 = 1;
```

### Mistake 5: Wrong Interrupt Vector
```c
// WRONG: Wrong interrupt number
void timer0_isr(void) interrupt 0 { }  // This is External 0!

// CORRECT: Use correct vector
void timer0_isr(void) interrupt 1 { }  // Timer 0 is vector 1
```

---

## Exam Day Checklist

### Before Starting (5 minutes)
- [ ] Read flowchart completely
- [ ] Identify required peripherals (Timer/UART/Interrupts)
- [ ] Check base code provided
- [ ] Note crystal frequency (usually 11.0592 MHz)
- [ ] Understand input/output requirements

### Writing Code (60 minutes)
- [ ] Include `#include <reg51.h>`
- [ ] Define seven segment codes if needed
- [ ] Write initialization functions
- [ ] Implement main logic following flowchart
- [ ] Add delay functions if needed
- [ ] Write ISRs if using interrupts
- [ ] Add comments for clarity

### Compiling (20 minutes)
- [ ] Build in Keil (F7)
- [ ] Fix all errors
- [ ] Fix all warnings (if possible)
- [ ] Generate HEX file
- [ ] Verify file size is reasonable

### Testing (40 minutes)
- [ ] Program microcontroller
- [ ] Verify programming success
- [ ] Test basic functionality
- [ ] Test with UART (if applicable)
- [ ] Test all flowchart branches
- [ ] Verify timing with oscilloscope

### Oscilloscope (20 minutes)
- [ ] Connect probe to correct pin
- [ ] Set appropriate time/div
- [ ] Set appropriate voltage/div
- [ ] Trigger on edge
- [ ] Measure frequency
- [ ] Measure duty cycle (if PWM)
- [ ] Take screenshot/photo if required

---

## Termite Settings

```
Port: COM3 (or your port)
Baud Rate: 9600
Data Bits: 8
Parity: None
Stop Bits: 1
Flow Control: None

Settings → Transmitted Text → Append CR+LF (optional)
```

---

## Oscilloscope Quick Guide

### For Timer Output (1 kHz square wave)
```
Time/Div: 200 µs (to see 2-3 cycles)
Voltage/Div: 2V (for 5V logic)
Trigger: Edge, Rising, 2.5V
Expected: Period = 1ms, Frequency = 1 kHz
```

### For PWM (50% duty cycle)
```
Time/Div: Adjust to see full cycle
Voltage/Div: 2V
Measure: ON time = OFF time (50%)
Use cursors to measure pulse width
```

### For UART (9600 baud)
```
Time/Div: 50 µs (to see one bit)
Voltage/Div: 2V
Trigger: Edge, Falling (start bit)
Expected: Bit time = 104 µs
```

---

## Emergency Fixes

### Nothing Works
1. Check power supply
2. Verify microcontroller is programmed
3. Check crystal oscillator
4. Test with simple LED blink code

### Seven Segment Shows Wrong Digits
1. Try inverting codes: `P1 = ~seg_code[digit];`
2. Check if Common Anode instead of Common Cathode
3. Verify port connections

### Timer Too Fast/Slow
1. Verify crystal frequency
2. Recalculate timer values
3. Check if using correct timer mode

### UART Gibberish
1. Check baud rate in Termite matches code
2. Verify TH1 value for your crystal
3. Check TX/RX connections (not swapped)

### Interrupt Not Working
1. Check EA = 1 (global enable)
2. Verify interrupt vector number
3. Check specific interrupt enable (ET0, ES, etc.)
4. Ensure timer is started (TR0 = 1)

---

## Last Minute Tips

1. **Read the flowchart twice** before writing code
2. **Use the base code** - don't start from scratch
3. **Test incrementally** - don't write everything at once
4. **Comment your code** - helps you and the examiner
5. **Keep it simple** - don't over-complicate
6. **Watch the time** - 3 hours goes fast
7. **Test early** - don't wait until the end
8. **Ask for help** if hardware isn't working
9. **Stay calm** - you've got this!
10. **Double-check connections** before powering on

---

## Good Luck! 🎓

Remember: The flowchart is your guide. Follow it step by step, and you'll do great!
