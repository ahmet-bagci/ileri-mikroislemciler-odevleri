
#include <stdint.h>            // uint8_t ve uint32_t veri tipleri
#include <stdbool.h>           // bool, true ve false tanimlari
#include "inc/hw_memmap.h"     // GPIO port adresleri
#include "inc/hw_types.h"      // HWREG makrosu icin gerekli tanimlar
#include "inc/hw_gpio.h"       // GPIO register ve kilit tanimlari
#include "driverlib/sysctl.h"  // Sistem saati ve gecikme fonksiyonlari
#include "driverlib/gpio.h"    // GPIO kontrol fonksiyonlari

#define LCD_PORT       GPIO_PORTB_BASE // LCD'nin baglandigi GPIOB portu
#define LCD_RS         GPIO_PIN_0      // PB0: Komut veya veri secimi
#define LCD_E          GPIO_PIN_1      // PB1: LCD etkinlestirme pini
#define LCD_DATA       (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7) // PB4-PB7 veri pinleri

#define KIRMIZI_LED    GPIO_PIN_1 // PF1: Kart uzerindeki kirmizi LED
#define SW1            GPIO_PIN_4 // PF4: Sureyi artiran buton
#define SW2            GPIO_PIN_0 // PF0: Sureyi azaltan buton

#define ADIM_MS        100       // Her basista sure degisim miktari
#define MIN_MS         100       // Minimum LED yanma ve sonme suresi
#define MAX_MS         2000      // Maksimum LED yanma ve sonme suresi

volatile uint32_t sure_ms = 500; // Baslangic LED yanma ve sonme suresi

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); } // Milisaniye cinsinden bekleme

void LCD_Yarim(uint8_t veri)     // LCD'ye 4 bitlik veri gonderir
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0); // Ust 4 biti PB4-PB7 pinlerine yazar
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E); // E pinini 1 yapar
    SysCtlDelay(200); // E sinyalini kisa sure 1 seviyesinde tutar
    GPIOPinWrite(LCD_PORT, LCD_E, 0); // E pinini 0 yaparak darbeyi tamamlar
    SysCtlDelay(200); // LCD'nin gonderilen veriyi islemesini bekler
}

void LCD_Komut(uint8_t komut)   // LCD'ye 8 bitlik komut gonderir
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0); // RS = 0 yaparak komut modunu secer
    LCD_Yarim(komut & 0xF0); // Komutun ust 4 bitini gonderir
    LCD_Yarim((komut << 4) & 0xF0); // Komutun alt 4 bitini gonderir
    bekle_ms(1); // LCD'nin komutu islemesi icin bekler
}

void LCD_Karakter(char c)       // LCD'ye tek bir karakter gonderir
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS); // RS = 1 yaparak veri modunu secer
    LCD_Yarim(c & 0xF0); // Karakterin ASCII kodunun ust 4 bitini gonderir
    LCD_Yarim((c << 4) & 0xF0); // Karakterin ASCII kodunun alt 4 bitini gonderir
    bekle_ms(1); // LCD'nin karakteri islemesi icin bekler
}

void LCD_Baslat(void)           // LCD'yi 4-bit calisma modunda baslatir
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0); // LCD kontrol ve veri pinlerini sifirlar
    bekle_ms(20); // LCD'ye enerji verildikten sonra 20 ms bekler

    LCD_Yarim(0x30); // Birinci senkronizasyon komutunu gonderir
    bekle_ms(5); // Komutlar arasinda 5 ms bekler

    LCD_Yarim(0x30); // Ikinci senkronizasyon komutunu gonderir
    bekle_ms(5); // Komutlar arasinda 5 ms bekler

    LCD_Yarim(0x30); // Ucuncu senkronizasyon komutunu gonderir
    bekle_ms(5); // Komutlar arasinda 5 ms bekler

    LCD_Yarim(0x20); // LCD'yi 4-bit calisma moduna gecirir
    bekle_ms(5); // Mod degisiminin tamamlanmasini bekler

    LCD_Komut(0x28); // 4-bit, 2 satir ve 5x8 karakter modunu secer
    LCD_Komut(0x0C); // Ekrani acar, imleci kapatir
    LCD_Komut(0x06); // Karakter yazildikca imleci saga ilerletir
    LCD_Komut(0x01); // Ekrandaki butun karakterleri temizler
    bekle_ms(2); // Ekran temizleme isleminin tamamlanmasini bekler
}

void LCD_Temizle(void) // LCD ekranini temizleme fonksiyonu
{
    LCD_Komut(0x01); // LCD'ye ekran temizleme komutunu gonderir
    bekle_ms(2); // Temizleme isleminin tamamlanmasini bekler
}

void LCD_Git(uint8_t satir, uint8_t sutun) // Imleci istenen satir ve sutuna goturur
{
    if (satir == 1) LCD_Komut(0x80 + sutun); // Birinci satirdaki istenen konuma gider
    if (satir == 2) LCD_Komut(0xC0 + sutun); // Ikinci satirdaki istenen konuma gider
}

void LCD_Yazi(const char *s) // LCD'ye metin yazdirma fonksiyonu
{
    while (*s != '\0') { // Metnin son karakterine kadar devam eder
        LCD_Karakter(*s); // Siradaki karakteri LCD'ye gonderir
        s++; // Bir sonraki karaktere gecer
    }
}

void LCD_SureGoster(void) // Guncel LED suresini LCD'nin ikinci satirinda gosterir
{
    uint32_t sayi = sure_ms; // Guncel sure degerini sayi degiskenine aktarir

    LCD_Git(2, 0); // Imleci ikinci satirin ilk sutununa goturur

    if (sayi >= 1000) LCD_Karakter('0' + sayi / 1000); // Varsa binler basamagini yazdirir
    LCD_Karakter('0' + (sayi / 100) % 10); // Yuzler basamagini ASCII karakterine cevirir
    LCD_Karakter('0' + (sayi / 10) % 10); // Onlar basamagini ASCII karakterine cevirir
    LCD_Karakter('0' + sayi % 10); // Birler basamagini ASCII karakterine cevirir
    LCD_Yazi(" ms  "); // Sure birimini yazar ve onceki sayidan kalan karakterleri siler
}

void Butonlari_Kontrol_Et(void) // SW1 ve SW2 butonlarini kontrol eder
{
    static uint8_t sw1_sayac = 0, sw2_sayac = 0; // Butonlarin kararli okunma sayaclari
    static bool sw1_basildi = false, sw2_basildi = false; // Butonlarin onceki basili durumlarini saklar
    bool degisti = false; // Sure degerinin degisip degismedigini tutar

    if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0) { // SW1 butonuna basilip basilmadigini kontrol eder
        if (sw1_sayac < 2) sw1_sayac++; // Basili okuma sayisini en fazla 2'ye cikarir
        if (sw1_sayac == 2 && !sw1_basildi) { // Kararli basisi dogrular ve tekrar sayilmasini engeller
            sw1_basildi = true; // SW1'in basili oldugunu kaydeder
            if (sure_ms < MAX_MS) { // Surenin maksimum sinirin altinda olup olmadigini kontrol eder
                sure_ms += ADIM_MS; // LED suresini 100 ms artirir
                degisti = true; // Surenin degistigini belirtir
            }
        }
    } else { // SW1 butonuna basilmiyorsa
        if (sw1_sayac > 0) sw1_sayac--; // Birakilma durumunu dogrulamak icin sayaci azaltir
        if (sw1_sayac == 0) sw1_basildi = false; // SW1'in birakildigini kaydeder
    }

    if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0) { // SW2 butonuna basilip basilmadigini kontrol eder
        if (sw2_sayac < 2) sw2_sayac++; // Basili okuma sayisini en fazla 2'ye cikarir
        if (sw2_sayac == 2 && !sw2_basildi) { // Kararli basisi dogrular ve tekrar sayilmasini engeller
            sw2_basildi = true; // SW2'nin basili oldugunu kaydeder
            if (sure_ms > MIN_MS) { // Surenin minimum sinirin ustunde olup olmadigini kontrol eder
                sure_ms -= ADIM_MS; // LED suresini 100 ms azaltir
                degisti = true; // Surenin degistigini belirtir
            }
        }
    } else { // SW2 butonuna basilmiyorsa
        if (sw2_sayac > 0) sw2_sayac--; // Birakilma durumunu dogrulamak icin sayaci azaltir
        if (sw2_sayac == 0) sw2_basildi = false; // SW2'nin birakildigini kaydeder
    }

    if (degisti) LCD_SureGoster(); // Sure degismisse LCD'deki degeri gunceller
}

void Bekle_ve_Dinle(uint32_t ms) // LED zamanlamasi boyunca butonlari kontrol eder
{
    uint32_t i; // Bekleme dongusunun sayaci

    for (i = 0; i < ms; i += 10) { // Bekleme suresini 10 ms'lik parcalara boler
        bekle_ms(10); // 10 ms bekler
        Butonlari_Kontrol_Et(); // Buton durumlarini kontrol eder
    }
}

int main(void) // Ana program fonksiyonu
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN); // Mikrodenetleyicinin sistem saatini 40 MHz yapar

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB); // LCD icin GPIOB portunun saatini etkinlestirir
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); // LED ve butonlar icin GPIOF portunun saatini etkinlestirir

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {} // GPIOB portunun hazir olmasini bekler
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {} // GPIOF portunun hazir olmasini bekler

    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY; // PF0 pininin kilidini acar
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2; // PF0 pininin ayarlarinin degistirilmesine izin verir
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0; // GPIOF kilit registerini tekrar kilitler

    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA); // LCD pinlerini cikis olarak ayarlar
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED); // PF1 pinini kirmizi LED cikisi yapar
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2); // PF4 ve PF0 pinlerini buton girisi yapar

    GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2, GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPU); // Butonlarin dahili pull-up direnclerini etkinlestirir

    LCD_Baslat(); // LCD'yi 4-bit modunda baslatir

    LCD_Git(1, 0); LCD_Yazi("SURE:"); // Birinci satira SURE: yazisini yazdirir
    LCD_SureGoster(); // Ikinci satira baslangic suresi olan 500 ms'yi yazdirir

    while (1) { // Programin surekli calismasini saglar
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED); // Kirmizi LED'i yakar
        Bekle_ve_Dinle(sure_ms); // LED yanarken butonlari kontrol ederek bekler
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0); // Kirmizi LED'i sondurur
        Bekle_ve_Dinle(sure_ms); // LED sonukken butonlari kontrol ederek bekler
    }
}
