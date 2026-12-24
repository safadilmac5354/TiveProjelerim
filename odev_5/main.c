#include "stdint.h"
#include "stdbool.h"
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.c"
#include "driverlib/timer.h"
#include "driverlib/timer.c"
#include "driverlib/interrupt.h"
#include "driverlib/adc.h"
#include "inc/hw_adc.h"
#include "driverlib/uart.h"
#include "inc/hw_uart.h"
#include "driverlib/pin_map.h"
#include <stdio.h>

#define LCD_PORT    GPIO_PORTB_BASE
#define LCD_RS      GPIO_PIN_0
#define LCD_E       GPIO_PIN_1
#define LCD_DATA    (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

uint32_t dizi[4];
volatile uint32_t ort = 0;
volatile int sicak = 0;

volatile int sn = 0, dk = 0, sa = 0;
volatile bool saat_guncelle = true;
volatile bool adc_guncelle = false;
bool metin_guncelle = true;
char sag_metin[8] = "SAAT   "; // 1. satýr sað taraf (7 karakter)

void bekle_ms(uint32_t ms) {
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void LCD_Yarim(uint8_t veri) {
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    SysCtlDelay(40);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    SysCtlDelay(40);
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

void LCD_Yazi(const char *s) {
    while (*s) LCD_Karakter(*s++);
}

void LCD_Git(uint8_t satir, uint8_t sutun) {
    if (satir == 1) LCD_Komut(0x80 + sutun);
    else            LCD_Komut(0xC0 + sutun);
}

void LCD_Baslat(void) {
    bekle_ms(20);
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);

    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x20); bekle_ms(5);

    LCD_Komut(0x28); // 4-bit, 2 satýr
    LCD_Komut(0x0C); // Ekran açýk, imleç kapalý
    LCD_Komut(0x06); // Saða doðru kaydýr
    LCD_Komut(0x01); // Ekraný temizle
    bekle_ms(2);
}

void UART0_Baslat(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTEnable(UART0_BASE);
}

void UART_Gonder(const char *s) {
    while (*s) UARTCharPut(UART0_BASE, *s++);
}

void ADCKesme(void) {
    ADCIntClear(ADC0_BASE, 1);
    ADCSequenceDataGet(ADC0_BASE, 1, dizi);
    ort = (dizi[0] + dizi[1] + dizi[2] + dizi[3]) / 4;
    sicak = (1475 - (2475 * (int)ort) / 4096) / 10;
    adc_guncelle = true;
}

void timerkesmesifonk(void) {
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    sn++;
    if (sn == 60) {
        sn = 0;
        dk++;
        if (dk == 60) {
            dk = 0;
            sa++;
            if (sa == 24) {
                sa = 0;
            }
        }
    }
    saat_guncelle = true;

    // Her saniye yeni bir ADC sýcaklýk ölçümü tetikle
    ADCProcessorTrigger(ADC0_BASE, 1);
}

void Timer0_Baslat(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1); // 1 saniye

    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    TimerEnable(TIMER0_BASE, TIMER_A);
}

void Saati_LCD_Yaz(void) {
    char zaman[9];
    zaman[0] = (sa / 10) + '0';
    zaman[1] = (sa % 10) + '0';
    zaman[2] = ':';
    zaman[3] = (dk / 10) + '0';
    zaman[4] = (dk % 10) + '0';
    zaman[5] = ':';
    zaman[6] = (sn / 10) + '0';
    zaman[7] = (sn % 10) + '0';
    zaman[8] = '\0';

    LCD_Git(1, 0);
    LCD_Yazi(zaman);
}

void Metni_LCD_Yaz(void) {
    LCD_Git(1, 9);
    LCD_Yazi(sag_metin);
}

int main(void) {
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // 40 MHz

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();
    UART0_Baslat();

    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}

    ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 2, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 3, ADC_CTL_TS | ADC_CTL_IE | ADC_CTL_END);
    ADCIntRegister(ADC0_BASE, 1, ADCKesme);
    ADCIntEnable(ADC0_BASE, 1);
    ADCSequenceEnable(ADC0_BASE, 1);
    IntEnable(INT_ADC0SS1);

    Timer0_Baslat();
    IntMasterEnable();

    // Açýlýþta ilk ölçümü ve ekraný bas
    ADCProcessorTrigger(ADC0_BASE, 1);
    Saati_LCD_Yaz();
    Metni_LCD_Yaz();

    char rx_buf[20];
    uint8_t idx = 0;

    while (1) {
        // 1. PC'den UART ile gelen saat (#SS:DD:SN) veya yazýyý oku
        while (UARTCharsAvail(UART0_BASE)) {
            char c = UARTCharGetNonBlocking(UART0_BASE);
            if (c == '\n' || c == '\r') {
                if (idx > 0) {
                    rx_buf[idx] = '\0';

                    if (rx_buf[0] == '#') {
                        if (idx >= 9 && rx_buf[3] == ':' && rx_buf[6] == ':') {
                            int y_sa = (rx_buf[1] - '0') * 10 + (rx_buf[2] - '0');
                            int y_dk = (rx_buf[4] - '0') * 10 + (rx_buf[5] - '0');
                            int y_sn = (rx_buf[7] - '0') * 10 + (rx_buf[8] - '0');

                            if (y_sa >= 0 && y_sa < 24 && y_dk >= 0 && y_dk < 60 && y_sn >= 0 && y_sn < 60) {
                                sa = y_sa;
                                dk = y_dk;
                                sn = y_sn;
                                saat_guncelle = true;
                            }
                        }
                    } else {
                        uint8_t i;
                        for (i = 0; i < 7; i++) {
                            if (i < idx) sag_metin[i] = rx_buf[i];
                            else         sag_metin[i] = ' ';
                        }
                        sag_metin[7] = '\0';
                        metin_guncelle = true;
                    }
                    idx = 0;
                }
            } else if (idx < 19) {
                rx_buf[idx++] = c;
            }
        }

        // 2. Saat deðiþtiyse 1. satýr sol tarafý güncelle
        if (saat_guncelle) {
            saat_guncelle = false;
            Saati_LCD_Yaz();
        }

        // 3. Yeni metin geldiyse 1. satýr sað tarafý güncelle
        if (metin_guncelle) {
            metin_guncelle = false;
            Metni_LCD_Yaz();
        }

        // 4. Yeni ADC ölçümü bittiyse 2. satýrý güncelle ve PC'ye UART'tan gönder
        if (adc_guncelle) {
            adc_guncelle = false;

            char buf[20];
            sprintf(buf, "T:%2dC  ADC:%4u ", sicak, (unsigned)ort);
            LCD_Git(2, 0);
            LCD_Yazi(buf);

            char tx[32];
            sprintf(tx, "ADC:%u,T:%d\n", (unsigned)ort, sicak);
            UART_Gonder(tx);
        }
    }
}
