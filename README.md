# İleri Mikroişlemciler Ödevleri

İleri Mikroişlemciler dersi kapsamında **Tiva C LaunchPad (EK-TM4C123GXL)** kartı ile yaptığım ödevler. Her klasörde ödevin açıklaması, çalışırken çekilmiş fotoğrafları ve Code Composer Studio'daki kodu (`.c` dosyası) bulunur.

## Kullanılan donanım ve yazılım

| | |
|---|---|
| Kart | EK-TM4C123GXL Tiva C Series LaunchPad |
| Mikrodenetleyici | TM4C123GH6PM (ARM Cortex-M4F) |
| Ekran | 16x2 karakter LCD (HD44780 uyumlu) |
| Geliştirme ortamı | Code Composer Studio 12.8, TI ARM Compiler 20.2.7.LTS |
| Kütüphane | TivaWare C Series 2.2.0.295 (driverlib) |
| Bilgisayar programları | SharpDevelop, C# Windows Forms (.NET Framework 4.0), 05 ve 06 numaralı ödevlerde |

## Ödevler

| # | Ödev | Konu |
|---|---|---|
| 01 | [RGB LED Renk Karışımı](01_RGB_LED_Renk_Karisimi) | GPIO çıkış, kart üzerindeki RGB LED ile mor, sarı, camgöbeği ve beyaz |
| 02 | [LCD İsim ve Kayan Yazı](02_LCD_Isim_ve_Kayan_Yazi) | 16x2 LCD'yi 4-bit modda sürme, isim ve numara, kayan yazı |
| 03 | [Butonla LED Süresi ve LCD](03_Butonla_LED_Suresi_ve_LCD) | SW1/SW2 butonlarıyla LED yanıp sönme süresini ayarlama ve süreyi LCD'de gösterme |
| 04 | [LCD Dijital Saat](04_LCD_Dijital_Saat) | SysTick ile saniye sayan dijital saat |
| 05 | [UART Seri Port ve LCD](05_UART_Seri_Port_LCD) | Bilgisayardan UART ile metin ve saat gönderme + C# seri port programı |
| 06 | [UART, ADC ve LCD](06_UART_ADC_LCD) | ADC okuma, LCD'de gösterme, bilgisayarla çift yönlü UART + C# seri port programı |

## LCD bağlantısı (02, 03, 04, 05, 06)

LCD 4-bit modda, GPIO B portuna bağlıdır:

| LCD pini | Kart pini |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4 – D7 | PB4 – PB7 |
| RW | GND |

## Kodu çalıştırma

1. Code Composer Studio'da **TM4C123GH6PM** için boş bir proje (Empty Project with main.c) oluştur.
2. Include yollarına TivaWare klasörünü ekle (`C:\ti\TivaWare_C_Series-2.2.0.295`).
3. Linker'a `driverlib\ccs\Debug\driverlib.lib` kütüphanesini ekle.
4. Projedeki `main.c` dosyasını ilgili ödev klasöründeki `.c` dosyasıyla değiştir, derle ve karta yükle.
5. 05 ve 06 numaralı ödevlerde bilgisayar tarafı için `pc_programi_sharpdevelop` klasöründeki `.sln` dosyasını SharpDevelop (ya da Visual Studio) ile aç ve çalıştır. Kartın COM port numarasını Aygıt Yöneticisi'nden bakarak gir.

---
Ahmet Bağcı
