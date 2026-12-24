#include "stdbool.h"
#include "stdint.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/pin_map.h"//ctrl+space ile yapılabilir.(hepsi öyle yapılacak)
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // Sistem clock'u 40 MHz.

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); // Port F'nin clock'unu açar.

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF))
    {
        // Port F hazır olana kadar bekler.
    }

    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, 14); // PF1, PF2 ve PF3 pinlerini çıkış yapar.

    GPIOPinWrite(GPIO_PORTF_BASE, 14, 0); // Başlangıçta üç rengi de söndürür.

    while (1)
    {
        GPIOPinWrite(GPIO_PORTF_BASE, 14, 6); // Kırmızı + mavi: mor.
        SysCtlDelay(10000000); // Yaklaşık 0,75 saniye bekler.

        GPIOPinWrite(GPIO_PORTF_BASE, 14, 10); // Kırmızı + yeşil: sarı.
        SysCtlDelay(10000000); // Yaklaşık 0,75 saniye bekler.

        GPIOPinWrite(GPIO_PORTF_BASE, 14, 12); // Mavi + yeşil: camgöbeği.
        SysCtlDelay(10000000); // Yaklaşık 0,75 saniye bekler.

        GPIOPinWrite(GPIO_PORTF_BASE, 14, 14); // Kırmızı + mavi + yeşil: beyaz.
        SysCtlDelay(10000000); // Yaklaşık 0,75 saniye bekler.

    }
}
