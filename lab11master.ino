// MASTER (sends 85 -> 170 -> 255 every second)

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

void SPI_MasterInit(void)
{
    // PB2 = SS, PB3 = MOSI, PB5 = SCK as output
    DDRB |= (1 << PB2) | (1 << PB3) | (1 << PB5);
    // PB4 (MISO) as input
    DDRB &= ~(1 << PB4);

    // SS high when idle (slave not selected)
    PORTB |= (1 << PB2);

    // SPCR: (Figure 18.5.1)
    // SPE  = 1 (enable SPI)
    // MSTR = 1 (master mode)
    // CPOL = 0, CPHA = 0  -> SPI mode 0 (Tables 18-3, 18-4)
    // SPR0 = 1, SPR1 = 0, SPI2X = 0 -> SCK = F_CPU/16 (Table 18-5)
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

void SPI_MasterTransmit(uint8_t data)
{
    // Select slave (SS low)
    PORTB &= ~(1 << PB2);

    // Start transmission (18.5.3)
    SPDR = data;

    // Wait until transfer finished (SPIF = 1) (18.5.2)
    while (!(SPSR & (1 << SPIF))) 
        ;

    // Deselect slave (SS high)
    PORTB |= (1 << PB2);
}

int main(void)
{
    SPI_MasterInit();

    uint8_t values[3] = {85, 170, 255};
    uint8_t i = 0;

    while (1)
    {
        SPI_MasterTransmit(values[i]);

        i++;
        if (i >= 3)
            i = 0;

        _delay_ms(1000);   // send once per second
    }
}
