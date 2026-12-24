#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/pin_map.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

// 16x2 LCD Pin Baðlantýlarý
#define LCD_PORT GPIO_PORTB_BASE
#define LCD_RS   GPIO_PIN_0
#define LCD_E    GPIO_PIN_1
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

volatile uint8_t saat = 0, dakika = 0, saniye = 0;
volatile bool ekran_guncelle = true;
bool ust_satir_guncelle = false;
char ust_satir_metin[17] = "SAAT";

void bekle_ms(uint32_t ms) {
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void LCD_Yarim(uint8_t veri) {
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    SysCtlDelay(SysCtlClockGet() / 300000);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    SysCtlDelay(SysCtlClockGet() / 300000);
}

void LCD_Komut(uint8_t komut) {
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut);
    LCD_Yarim(komut << 4);
    bekle_ms(2);
}

void LCD_Karakter(char c) {
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(c);
    LCD_Yarim(c << 4);
    bekle_ms(2);
}

void LCD_Baslat(void) {
    bekle_ms(20);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(1);
    LCD_Yarim(0x30); bekle_ms(1);
    LCD_Yarim(0x20); bekle_ms(1);

    LCD_Komut(0x28); // 4-bit, 2 satýr
    LCD_Komut(0x0C); // Ekran açýk, imleç kapalý
    LCD_Komut(0x06); // Saða kayarak yazma
    LCD_Komut(0x01); // Ekraný temizle
    bekle_ms(2);
}

void LCD_Git(uint8_t satir, uint8_t sutun) {
    uint8_t adres = (satir == 1) ? (0x80 + sutun) : (0xC0 + sutun);
    LCD_Komut(adres);
}

void LCD_Yazi(const char *s) {
    while (*s) {
        LCD_Karakter(*s++);
    }
}

void Timer0A_ISR(void) {
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    saniye++;
    if (saniye >= 60) {
        saniye = 0;
        dakika++;
        if (dakika >= 60) {
            dakika = 0;
            saat++;
            if (saat >= 24) {
                saat = 0;
            }
        }
    }
    ekran_guncelle = true;
}

void UART0_Baslat(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                        (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE));
}

void Timer0_Baslat(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);

    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0A_ISR);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);
}

void Saati_LCD_Yaz(void) {
    char zaman[9];
    zaman[0] = (saat / 10) + '0';
    zaman[1] = (saat % 10) + '0';
    zaman[2] = ':';
    zaman[3] = (dakika / 10) + '0';
    zaman[4] = (dakika % 10) + '0';
    zaman[5] = ':';
    zaman[6] = (saniye / 10) + '0';
    zaman[7] = (saniye % 10) + '0';
    zaman[8] = '\0';

    LCD_Git(2, 4);
    LCD_Yazi(zaman);
}

void Ust_Satiri_LCD_Yaz(void) {
    LCD_Git(1, 0);
    LCD_Yazi("                "); // Eski yazýyý temizle (16 boþluk)
    LCD_Git(1, 0);
    LCD_Yazi(ust_satir_metin);
}

int main(void) {
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();
    UART0_Baslat();
    Timer0_Baslat();

    Ust_Satiri_LCD_Yaz();

    char rx_buf[20];
    uint8_t idx = 0;

    while (1) {
        while (UARTCharsAvail(UART0_BASE)) {
            char c = UARTCharGetNonBlocking(UART0_BASE);
            if (c == '\n' || c == '\r') {
                if (idx > 0) {
                    rx_buf[idx] = '\0';

                    // Ýlk karakter '#' ise gelen veri SAATTÝR (Örnek: #14:30:00)
                    if (rx_buf[0] == '#') {
                        if (idx >= 9 && rx_buf[3] == ':' && rx_buf[6] == ':') {
                            uint8_t y_saat = (rx_buf[1] - '0') * 10 + (rx_buf[2] - '0');
                            uint8_t y_dak  = (rx_buf[4] - '0') * 10 + (rx_buf[5] - '0');
                            uint8_t y_san  = (rx_buf[7] - '0') * 10 + (rx_buf[8] - '0');

                            if (y_saat < 24 && y_dak < 60 && y_san < 60) {
                                saat = y_saat;
                                dakika = y_dak;
                                saniye = y_san;
                                ekran_guncelle = true;
                            }
                        }
                    }
                    // Ýlk karakter '#' deðilse gelen veri NORMAL YAZIDIR (Örnek: MERHABA)
                    else {
                        uint8_t i;
                        for (i = 0; i < idx && i < 16; i++) {
                            ust_satir_metin[i] = rx_buf[i];
                        }
                        ust_satir_metin[i] = '\0';
                        ust_satir_guncelle = true;
                    }
                    idx = 0;
                }
            } else if (idx < 19) {
                rx_buf[idx++] = c;
            }
        }

        if (ust_satir_guncelle) {
            ust_satir_guncelle = false;
            Ust_Satiri_LCD_Yaz();
        }

        if (ekran_guncelle) {
            ekran_guncelle = false;
            Saati_LCD_Yaz();
        }
    }
}
