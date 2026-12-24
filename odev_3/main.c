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

#define LCD_PORT    GPIO_PORTB_BASE
#define LCD_RS      GPIO_PIN_0
#define LCD_E       GPIO_PIN_1
#define LCD_DATA    (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)


int sn, dk ,sa;
void timerkesmesifonk(){

    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

   /* GPIOPinWrite(GPIO_PORTF_BASE, 14, 14);
    SysCtlDelay(300000);
    GPIOPinWrite(GPIO_PORTF_BASE, 14, 0);
    SysCtlDelay(300000);*/

    sn++;
    if(sn==60){
        dk++; sn=0;
    if(dk==60){
        sa++; dk=0;
        if(sa==24){
            sa=0;
         }
      }
   }
    //hesapla
    //8 tane karakter lcd ye gönder
}
void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }
void LCD_Yarim(uint8_t veri) // ust 4 biti PB4-PB7'ye yazar, E darbesi verir.
{

        GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
        GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
        SysCtlDelay(40);
        GPIOPinWrite(LCD_PORT, LCD_E, 0);
        SysCtlDelay(40);
}
void LCD_Komut(uint8_t komut) // RS = 0, once ust sonra alt 4 bit
{

       GPIOPinWrite(LCD_PORT, LCD_RS, 0);
       LCD_Yarim(komut);
       LCD_Yarim(komut << 4);
       bekle_ms(2);
}
void LCD_Karakter(char c) // RS = 1, once ust sonra alt 4 bit
{

       GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
       LCD_Yarim(c);
       LCD_Yarim(c << 4);
       bekle_ms(2);
}
void LCD_Yazi(const char *s) {  while (*s) LCD_Karakter(*s++);}

void LCD_Git(uint8_t satir, uint8_t sutun) { /* TODO */
    if (satir == 1) LCD_Komut(0x80 + sutun);
       else            LCD_Komut(0xC0 + sutun);
}
void LCD_Baslat(void) // 3 x 0x30, 0x20, 0x28, 0x0C, 0x06, 0x01
{

        bekle_ms(20);
        GPIOPinWrite(LCD_PORT, LCD_RS, 0);

        LCD_Yarim(0x30); bekle_ms(5);
        LCD_Yarim(0x30); bekle_ms(5);
        LCD_Yarim(0x30); bekle_ms(5);
        LCD_Yarim(0x20); bekle_ms(5);// sadece üst baytlar senkronize ve 4 bit moda geçmek için basýldý bu 4 ü

        LCD_Komut(0x28);//5x8 büyüklük
        LCD_Komut(0x0C);//imlec kapalý
        LCD_Komut(0x06);//saða doðru kaydýr
        LCD_Komut(0x01);//ekraný temizle
}
void LCD_Temizle(){
    LCD_Komut(0x01);
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // 40 MHz
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    IntEnable(INT_TIMER0A);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR)  |= 0x01;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3);

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_0|GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_0|GPIO_PIN_4, GPIO_STRENGTH_4MA, GPIO_PIN_TYPE_STD_WPU);
   // GPIOIntTypeSet(GPIO_PORTF_BASE, GPIO_PIN_4, GPIO_FALLING_EDGE);

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet()/25 -1);

    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    TimerEnable(TIMER0_BASE, TIMER_A);
    IntMasterEnable();

     sn=0; dk=0; sa=0;

    LCD_Baslat();

    while (1) {

        LCD_Git(1, 0);
        LCD_Karakter('0' + sa / 10);
        LCD_Karakter('0' + sa % 10);
        LCD_Karakter(':');
        LCD_Karakter('0' + dk / 10);
        LCD_Karakter('0' + dk % 10);
        LCD_Karakter(':');
        LCD_Karakter('0' + sn / 10);
        LCD_Karakter('0' + sn % 10);

        if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0) {   // basýldý
            bekle_ms(30);                                      // debounce
            while (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0) {}   // býrakýlana kadar bekle

            IntMasterDisable();
            dk += 15;
            if (dk >= 60) {
                dk -= 60;
                sa = (sa + 1) % 24;
            }
            IntMasterEnable();

        }
        if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0) {
            bekle_ms(30);
            while (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0) {}

            IntMasterDisable();
            dk -= 15;
            if (dk < 0) {
                dk += 60;
                sa = (sa + 23) % 24;

            }
            IntMasterEnable();

        }

    }
}
