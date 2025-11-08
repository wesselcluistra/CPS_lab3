/*
 * Exercise 1: Sleep mode with Timer1 wake-up
 * Target: ATmega328PB Xplained Mini
 */

#define F_CPU 16000000UL        // interne klok 16 MHz
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <util/delay.h>

#define LED_PIN PB5             // onboard LED op PORTB5

// --- Interrupt Service Routine voor Timer1 ---
ISR(TIMER1_COMPA_vect)
{
    // MCU wordt hier automatisch wakker
    PORTB |= (1 << LED_PIN);     // LED aan
    _delay_ms(100);              // LED 0,1 s aan
    PORTB &= ~(1 << LED_PIN);    // LED uit
}

// --- Timer1-instelling voor 1 s ---
void timer1_init(void)
{
    TCCR1A = 0;                  // normale werking
    TCCR1B = (1 << WGM12);       // CTC-modus (OCR1A = top)
    OCR1A  = 15624;              // 1 s bij 16 MHz / 1024
    TIMSK1 = (1 << OCIE1A);      // interrupt aan
    TCCR1B |= (1 << CS12) | (1 << CS10); // prescaler = 1024
}

int main(void)
{
    // LED-pin als uitgang
    DDRB |= (1 << DDB5);
    PORTB &= ~(1 << LED_PIN);

    // Timer1 activeren
    timer1_init();

    // Globale interrupts aan
    sei();

    // Sleep mode: Idle (timers actief)
    set_sleep_mode(SLEEP_MODE_IDLE);

    while (1)
    {
        sleep_enable();   // Slaap toestaan
        sleep_cpu();      // CPU gaat slapen
        sleep_disable();  // wakker na ISR
        // Hier kunnen eventueel andere taken na het ontwaken
    }
}