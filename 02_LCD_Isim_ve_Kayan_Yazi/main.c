
#include <stdint.h>           // Sabit boyutlu veri tipleri
#include <stdbool.h>          // Mantiksal veri tipi
#include "inc/hw_memmap.h"    // Donanim port adresleri
#include "driverlib/sysctl.h" // Sistem saati ve gecikme fonksiyonlari
#include "driverlib/gpio.h"   // GPIO kontrol fonksiyonlari

#define LCD_PORT GPIO_PORTB_BASE  // LCD'nin baglandigi port
#define LCD_RS GPIO_PIN_0         // PB0: Komut veya veri secimi
#define LCD_E GPIO_PIN_1          // PB1: Etkinlestirme pini
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7) // Veri pinleri

void bekle_ms(uint32_t ms) // Milisaniye cinsinden bekleme fonksiyonu
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms); // Sistem saatine gore gecikme olusturur
}

void LCD_Yarim(uint8_t veri) // LCD'ye ust 4 biti gonderir ve E darbesi verir
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0); // Verinin ust 4 bitini PB4-PB7'ye yazar
    SysCtlDelay(40); // Verinin kararlı hale gelmesini bekler
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E); // E pinini 1 yapar
    SysCtlDelay(40); // E pinini kisa sure 1 seviyesinde tutar
    GPIOPinWrite(LCD_PORT, LCD_E, 0); // E pinini 0 yapar
    SysCtlDelay(700); // LCD'nin veriyi islemesini bekler
}

void LCD_Komut(uint8_t komut) // LCD'ye bir komut bayti gonderir
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0); // RS = 0 yaparak komut modunu secer
    LCD_Yarim(komut & 0xF0); // Komutun ust 4 bitini gonderir
    LCD_Yarim(komut << 4); // Komutun alt 4 bitini sola kaydirarak gonderir

    if (komut == 0x01 || komut == 0x02) // Temizleme veya basa donme komutunu kontrol eder
    {
        bekle_ms(2); // Bu komutlar icin 2 ms bekler
    }
}

void LCD_Karakter(char c) // LCD'ye bir ASCII karakteri gonderir
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS); // RS = 1 yaparak veri modunu secer
    LCD_Yarim(c & 0xF0); // Karakterin ust 4 bitini gonderir
    LCD_Yarim(c << 4); // Karakterin alt 4 bitini gonderir
}

void LCD_Temizle(void) // LCD ekranini temizler
{
    LCD_Komut(0x01); // Ekrani temizleme komutunu gonderir
}

void LCD_Baslat(void) // LCD'yi 4-bit modunda baslatir
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0); // LCD pinlerini sifirlar

    bekle_ms(40); // LCD'ye enerji verildikten sonra bekler

    GPIOPinWrite(LCD_PORT, LCD_RS, 0); // Komut modunu secer

    LCD_Yarim(0x30); // Birinci senkronizasyon komutunu gonderir
    bekle_ms(5); // 5 ms bekler

    LCD_Yarim(0x30); // Ikinci senkronizasyon komutunu gonderir
    bekle_ms(5); // 5 ms bekler

    LCD_Yarim(0x30); // Ucuncu senkronizasyon komutunu gonderir
    bekle_ms(5); // 5 ms bekler

    LCD_Yarim(0x20); // LCD'yi 4-bit moduna gecirir
    bekle_ms(5); // Mod degisiminden sonra bekler

    LCD_Komut(0x28); // 4-bit, 2 satir, 5x8 karakter modunu secer
    LCD_Komut(0x0C); // Ekrani acar, imleci kapatir
    LCD_Komut(0x06); // Karakter yazildikca imleci saga ilerletir
    LCD_Temizle(); // LCD ekranini temizler
}

void LCD_Git(uint8_t satir, uint8_t sutun) // Imleci belirtilen satir ve sutuna goturur
{
    if (satir == 1 && sutun < 16) // Birinci satir ve gecerli sutun kontrolu
    {
        LCD_Komut(0x80 + sutun); // Birinci satirdaki istenen konuma gider
    }
    else if (satir == 2 && sutun < 16) // Ikinci satir ve gecerli sutun kontrolu
    {
        LCD_Komut(0xC0 + sutun); // Ikinci satirdaki istenen konuma gider
    }
}

void LCD_Yazi(const char *s) // LCD'ye karakter karakter metin yazar
{
    while (*s != '\0') // Metnin sonuna kadar devam eder
    {
        LCD_Karakter(*s); // Siradaki karakteri LCD'ye gonderir
        s++; // Bir sonraki karaktere gecer
    }
}

int main(void) // Ana program
{
    int konum; // Kayan yazinin baslangic konumu
    int sutun; // LCD sutun numarasi
    int harf; // Kayan yazidaki karakterin numarasi
    char yazi[] = "MIKROISLEMCI"; // Kaydirilacak 12 karakterlik metin

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // Sistem saatini 40 MHz yapar. Datasheet syf.222 den incelenebilir

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB); // GPIOB portunun saatini etkinlestirir
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {} // Portun hazir olmasini bekler

    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA); // LCD pinlerini cikis olarak ayarlar

    LCD_Baslat(); // LCD ekranini baslatir

    LCD_Git(1, 2); // Birinci satirin 3. sutununa gider
    LCD_Yazi("AHMET BAGCI"); // Ad ve soyadi ortalayarak yazar

    LCD_Git(2, 3); // Ikinci satirin 4. sutununa gider
    LCD_Yazi("B220100056"); // Ogrenci numarasini ortalayarak yazar

    LCD_Komut(0x0E); // Imleci acar
    bekle_ms(250); // Imlecin gorunmesi icin bekler
    LCD_Komut(0x0C); // Imleci kapatir

    LCD_Komut(0x18); // Ekrani bir konum sola kaydirir
    bekle_ms(250); // Kayma isleminin gorulmesi icin bekler

    LCD_Komut(0x1C); // Ekrani bir konum saga kaydirir
    bekle_ms(250); // Kayma isleminin gorulmesi icin bekler

    bekle_ms(2250); // Ilk goruntunun suresini yaklasik 3 saniyeye tamamlar

    LCD_Temizle(); // Ad soyad ve numaranin bulundugu ekrani temizler

    while (1) // Kayan yaziyi surekli tekrarlar
    {
        for (konum = 16; konum >= -12; konum--) // Yaziyi sagdan sola birer sutun kaydirir
        {
            LCD_Git(2, 0); // Imleci ikinci satirin basina goturur

            for (sutun = 0; sutun < 16; sutun++) // Ikinci satirin 16 sutununu kontrol eder
            {
                harf = sutun - konum; // Sutuna denk gelen karakter numarasini hesaplar

                if (harf >= 0 && harf < 12) // Karakterin yazi icinde olup olmadigini kontrol eder
                {
                    LCD_Karakter(yazi[harf]); // Uygun karakteri ekrana yazar
                }
                else // Sutunda yazinin bir karakteri yoksa
                {
                    LCD_Karakter(' '); // Bosluk yazar
                }
            }

            bekle_ms(200); // Her kaydirma adimindan sonra 200 ms bekler
        }
    }
}
