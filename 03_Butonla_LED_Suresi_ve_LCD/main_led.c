
#include <stdint.h>            // uint32_t ve uint8_t veri tipleri
#include <stdbool.h>           // bool, true ve false tanimlari
#include "inc/hw_memmap.h"     // GPIO port adresleri
#include "inc/hw_types.h"      // HWREG makrosu icin gerekli tanimlar
#include "inc/hw_gpio.h"       // GPIO kilit ve kontrol register tanimlari
#include "driverlib/sysctl.h"  // Sistem saati ve gecikme fonksiyonlari
#include "driverlib/gpio.h"    // GPIO kontrol fonksiyonlari

#define KIRMIZI_LED    GPIO_PIN_1  // PF1 pinindeki kirmizi LED
#define SW1            GPIO_PIN_4  // PF4 pinindeki birinci buton
#define SW2            GPIO_PIN_0  // PF0 pinindeki ikinci buton

#define ADIM_MS        100   // Her buton basiminda degisecek sure
#define MIN_MS         100   // LED icin minimum sure
#define MAX_MS         2000  // LED icin maksimum sure

volatile uint32_t sure_ms = 500; // LED'in baslangic yanma ve sonme suresi

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); } // Milisaniye cinsinden bekleme fonksiyonu

void Butonlari_Kontrol_Et(void) // SW1 ve SW2 butonlarini kontrol eder
{
    static uint8_t sw1_sayac = 0, sw2_sayac = 0; // Butonlarin kararli okunma sayaclari
    static bool sw1_basildi = false, sw2_basildi = false; // Butonlarin basili olma durumlari

    if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0) { // SW1'e basilmis mi kontrol eder
        if (sw1_sayac < 2) sw1_sayac++; // Sayaci en fazla 2'ye kadar artirir
        if (sw1_sayac == 2 && !sw1_basildi) { // Basisi dogrular ve daha once sayilmadigini kontrol eder
            sw1_basildi = true; // SW1'in basili oldugunu kaydeder
            if (sure_ms < MAX_MS) sure_ms += ADIM_MS; // Sureyi 100 ms artirir, 2000 ms'yi gecirmez
        }
    } else { // SW1 basili degilse
        if (sw1_sayac > 0) sw1_sayac--; // Birakilma durumunu dogrulamak icin sayaci azaltir
        if (sw1_sayac == 0) sw1_basildi = false; // Butonun birakildigini kaydeder
    }

    if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0) { // SW2'ye basilmis mi kontrol eder
        if (sw2_sayac < 2) sw2_sayac++; // Sayaci en fazla 2'ye kadar artirir
        if (sw2_sayac == 2 && !sw2_basildi) { // Basisi dogrular ve daha once sayilmadigini kontrol eder
            sw2_basildi = true; // SW2'nin basili oldugunu kaydeder
            if (sure_ms > MIN_MS) sure_ms -= ADIM_MS; // Sureyi 100 ms azaltir, 100 ms'nin altina indirmez
        }
    } else { // SW2 basili degilse
        if (sw2_sayac > 0) sw2_sayac--; // Birakilma durumunu dogrulamak icin sayaci azaltir
        if (sw2_sayac == 0) sw2_basildi = false; // Butonun birakildigini kaydeder
    }
}

void Bekle_ve_Dinle(uint32_t ms) // Beklerken butonlari da kontrol eder
{
    uint32_t i; // Dongu sayaci
    for (i = 0; i < ms; i += 10) { // Bekleme suresini 10 ms'lik parcalara boler
        bekle_ms(10); // 10 milisaniye bekler
        Butonlari_Kontrol_Et(); // Her beklemeden sonra butonlari kontrol eder
    }
}

int main(void) // Ana program
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN); // Sistem saatini 40 MHz yapar

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); // GPIOF portunun saatini etkinlestirir
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {} // GPIOF portunun hazir olmasini bekler

    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY; // PF0 pininin kilidini acar
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2; // PF0 pininin ayarlarinin degistirilmesine izin verir
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0; // GPIOF kilit registerini tekrar kilitler

    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED); // PF1 pinini LED cikisi olarak ayarlar
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2); // PF4 ve PF0 pinlerini giris olarak ayarlar
    GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2, GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPU); // Iki butonun dahili pull-up direnclerini etkinlestirir

    while (1) { // Programin surekli calismasini saglar
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED); // Kirmizi LED'i yakar
        Bekle_ve_Dinle(sure_ms); // LED yanarken bekler ve butonlari kontrol eder
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0); // Kirmizi LED'i sondurur
        Bekle_ve_Dinle(sure_ms); // LED sonukken bekler ve butonlari kontrol eder
    }
}
