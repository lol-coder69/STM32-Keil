#include <Uart_Header.h>
#define GPIOAEN (1U << 0)
#define UART2EN (1U << 17)
#define PERIPHERALCLK 42000000
#define BAUDRATE 115200
#define TRXEN (1U << 3)
#define USARTEN (1U << 13) //USART Enable
#define SR_TRXE (1U << 7)
void Uart_print(int ch);
static uint16_t CalculateBaudRate(uint32_t peripheralClk, uint32_t BaudRate);
int dispChar(int ch);
void Uart_config()
{
	RCC -> AHB1ENR |= GPIOAEN;
	GPIOA -> MODER &= ~(3U << (2*2));
	GPIOA -> MODER |= (2U << (2*2));
	//alternate Function Low Register
	GPIOA -> AFR[0] &= ~(1U << 11);	
	GPIOA -> AFR[0] |= (1U << 10);	
    GPIOA -> AFR[0] |= (1U << 9);
	GPIOA -> AFR[0] |= (1U << 8);
	//Enabling the RCC register 
    RCC -> APB1ENR |= UART2EN;
	USART2 -> BRR = CalculateBaudRate(PERIPHERALCLK, BAUDRATE);
	USART2 -> CR1 = TRXEN;
	USART2 -> CR1 |= USARTEN;
}
void Uart_print(int ch)
{
	while(!(USART2 -> SR & SR_TRXE))
	{
	}
	USART2 -> DR = (ch & 0xFF);
}
int dispChar(int ch)
{
	Uart_print(ch);
	return ch;
}
static uint16_t CalculateBaudRate(uint32_t peripheralClk, uint32_t BaudRate)
{
	return ((peripheralClk+(BaudRate/2))/BaudRate);
}
