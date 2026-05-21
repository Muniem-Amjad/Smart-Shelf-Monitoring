void check_shelf(void)
{
    uint8_t sensors = 0;
    uint8_t occupied = 0;

    sensors = PIND;

    // Slot 1 - IR on D2, Green on A0 (PC0), Red on D8 (PB0)
    if (sensors & (1 << PD2))    // HIGH = object detected
    {
        PORTC |=  (1 << PC0);   // green ON
        PORTB &= ~(1 << PB0);   // red OFF
        occupied++;
    }
    else
    {
        PORTC &= ~(1 << PC0);   // green OFF
        PORTB |=  (1 << PB0);   // red ON
    }

    // Slot 2 - IR on D3, Green on A1 (PC1), Red on D9 (PB1)
    if (sensors & (1 << PD3))
    {
        PORTC |=  (1 << PC1);
        PORTB &= ~(1 << PB1);
        occupied++;
    }
    else
    {
        PORTC &= ~(1 << PC1);
        PORTB |=  (1 << PB1);
    }

    // Slot 3 - IR on D4, Green on A2 (PC2), Red on D10 (PB2)
    if (sensors & (1 << PD4))
    {
        PORTC |=  (1 << PC2);
        PORTB &= ~(1 << PB2);
        occupied++;
    }
    else
    {
        PORTC &= ~(1 << PC2);
        PORTB |=  (1 << PB2);
    }

    // Slot 4 - IR on D5, Green on A3 (PC3), Red on D11 (PB3)
    if (sensors & (1 << PD5))
    {
        PORTC |=  (1 << PC3);
        PORTB &= ~(1 << PB3);
        occupied++;
    }
    else
    {
        PORTC &= ~(1 << PC3);
        PORTB |=  (1 << PB3);
    }

    // Buzzer ON if all 4 full or all 4 empty
    if (occupied == 4 || occupied == 0)
    {
        PORTD |=  (1 << PD7);
    }
    else
    {
        PORTD &= ~(1 << PD7);
    }
}

// Timer1 ISR - fires every 1 second
ISR(TIMER1_OVF_vect)
{
    TCNT1 = 49911;
    check_shelf();
}

int main(void)
{
    // D2-D5 input (IR sensors), D7 output (buzzer)
    DDRD  = 0b10000000;
    PORTD = 0b00000000;   // no pull-ups needed, sensor drives pin

    // D8-D11 output (red LEDs) = PB0-PB3
    DDRB  = 0b00001111;
    PORTB = 0b00001111;   // all red ON at start

    // A0-A3 output (green LEDs) = PC0-PC3
    DDRC  = 0b00001111;
    PORTC = 0x00;         // all green OFF at start

    // Run check once immediately
    check_shelf();

    // Timer1 - Normal mode, Prescaler 1024
    TCCR1A = 0x00;
    TCCR1B = (1 << CS12) | (1 << CS10);
    TCNT1  = 49911;
    TIMSK1 = (1 << TOIE1);

    sei();

    while (1)
    {
    }

    return 0;
}