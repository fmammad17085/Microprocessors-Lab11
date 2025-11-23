// -------- SLAVE (simple version) --------


#include <avr/io.h>

// -------- UART --------
void uart_init(void)
{
  // (20-1):  UBRR0 = FCPU / (16×BAUD) – 1, For 16 MHz and 9600 baud = 103 
uint16_t ubrr = 103; // Eq. (20-1) for 9600 baud
UBRR0H = (uint8_t)(ubrr >> 8); //(page 149 datasheet)
UBRR0L = (uint8_t)ubrr;


    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // Table 19-7 8 data bits (UCSZ01 = 11)
    UCSR0B = (1 << TXEN0);                  // enable TX only
}

void uart_send(char c)
{
    while (!(UCSR0A & (1 << UDRE0))); // Wait until Receive Complete (RXC0) = 1, Table 19.10.2 bit 5
    UDR0 = c; // Write data to UART Data Register
    // Datasheet: Section 19.10.1 UDR0 – USART I/O Data Register
}

// Convert number → ASCII and send via UART
void uart_send_number(uint8_t v)
{
    uart_send( (v/100) + '0' );
    uart_send( ((v/10)%10) + '0' );
    uart_send( (v%10) + '0' );
    uart_send('\n');
}

// -------- SPI SLAVE --------
void SPI_SlaveInit(void)
{
   // MISO (PB4) must be output for SPI Slave
    // Datasheet: Table 18-1. SPI Pin Functions
    DDRB |= (1 << PB4);  // MISO output
      // Enable SPI → SPE = 1
    // Leave MSTR = 0 (default) → slave mode
    SPCR = (1 << SPE);   // enable SPI, slave mode (18.5.1)
}
// Receive one SPI byte from the master
uint8_t SPI_SlaveReceive(void)
{
  // Wait for transfer complete
    // SPIF = 1 → transfer finished (18.5.1)
    while (!(SPSR & (1 << SPIF)));
    return SPDR;
}

int main(void)
{
    SPI_SlaveInit();
    uart_init();

    while (1)
    {
        uint8_t v = SPI_SlaveReceive();
        uart_send_number(v);    // prints 085, 170, 255, ...
    }
}