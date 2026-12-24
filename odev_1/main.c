#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCD_PORT GPIO_PORTB_BASE
#define LCD_RS GPIO_PIN_0
#define LCD_E GPIO_PIN_1
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

void bekle_ms(uint32_t ms) {
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void LCD_Yarim(uint8_t veri) // üst 4 biti PB4-PB7'ye yazar, E darbesi verir
{
    // Veriyi PB4-PB7 pinlerine yerleþtir (üst 4 bit doðrudan maskelenir)
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);

    // E pinini 1 yap (Enable darbesi)
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    SysCtlDelay(SysCtlClockGet() / 300000); // Çok kýsa bir gecikme (~10-20us)   FGFGF

    // E pinini 0 yap
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    SysCtlDelay(SysCtlClockGet() / 300000);
}

void LCD_Komut(uint8_t komut) // RS = 0, önce üst sonra alt 4 bit
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0); // Komut modu (RS = 0)
    LCD_Yarim(komut);                  // Önce üst 4 bit
    LCD_Yarim(komut << 4);             // Sonra alt 4 bit üste kaydýrýlarak gönderilir
    bekle_ms(2);
}

void LCD_Karakter(char c) // RS = 1, önce üst sonra alt 4 bit
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS); // Veri modu (RS = 1)
    LCD_Yarim(c);                           // Önce üst 4 bit
    LCD_Yarim(c << 4);                      // Sonra alt 4 bit
    bekle_ms(2);
}

void LCD_Baslat(void) // 3 x 0x30, 0x20, 0x28, 0x0C, 0x06, 0x01
{
    bekle_ms(20); // 15 ms'den fazla enerji beklemesi

    // 3 kez 0x30 göndererek 8-bit/4-bit senkronizasyonunu saðla
    LCD_Yarim(0x30); bekle_ms(5);
    LCD_Yarim(0x30); bekle_ms(1);
    LCD_Yarim(0x30); bekle_ms(1);

    // 4-bit moda geçiþ komutu
    LCD_Yarim(0x20); bekle_ms(1);

    // LCD Konfigürasyon Komutlarý
    LCD_Komut(0x28); // 4-bit mod, 2 satýr, 5x8 matris
    LCD_Komut(0x0C); // Ekran açýk, imleç kapalý (Display ON, Cursor OFF)
    LCD_Komut(0x06); // Otomatik imleç saða kayma modu (Entry Mode Set)
    LCD_Komut(0x01); // Ekraný temizle
    bekle_ms(2);
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    uint8_t adres;
    if (satir == 1)
        adres = 0x80 + sutun; // 1. satýr baþlangýç adresi 0x80
    else if (satir == 2)
        adres = 0xC0 + sutun; // 2. satýr baþlangýç adresi 0xC0
    else
        adres = 0x80;

    LCD_Komut(adres);
}

void LCD_Yazi(const char *s)
{
    while (*s) {
        LCD_Karakter(*s++);
    }
}

int main(void)
{
    // Sistem saatini 40 MHz'e ayarla
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    // GPIOB çevrebirimini etkinleþtir
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}

    // RS, E ve Data pinlerini çýkýþ olarak ayarla
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    // LCD'yi baþlat
    LCD_Baslat();

    // 1. Satýr ve 2. Satýra metinleri ortalanmýþ þekilde yazdýr
    LCD_Git(1, 3); LCD_Yazi("SAFA DILMAC");   // Ad Soyad
    LCD_Git(2, 3); LCD_Yazi("B220100015");   // Öðrenci Numarasý

    // Ekstra Ýsteyenler Ýçin: Ýmleci geçici olarak yanýp söner hale getir (0x0F veya 0x0E komutu)
    LCD_Komut(0x0E);
    bekle_ms(1500);
    LCD_Komut(0x0C); // Ýmleci tekrar kapat

    // 3 saniye bekle
    bekle_ms(3000);

    // Ekraný temizle
    LCD_Komut(0x01);
    bekle_ms(2);

    // 2. satýra "MIKROISLEMCI" yaz ve ekranda kaydýrma efekti baþlat
    LCD_Git(2, 2);
    LCD_Yazi("2026/2027 ILERI MIKROISLEMCILER DERSI");

    while (1)
    {
        // Ekraný sola kaydýrma komutu (0x18) ile metnin akmasýný saðla
        LCD_Komut(0x18);
        bekle_ms(400);
    }
}
