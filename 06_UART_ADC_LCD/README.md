# 06 – UART, ADC ve LCD

05 numaralı projenin geliştirilmiş halidir. Kart, PE3 pinindeki analog gerilimi ADC ile okur ve LCD'de gösterir. Bilgisayardaki seri port programıyla iki yönlü haberleşir: bilgisayar saat ve metin gönderir, kart da saati, ADC değerini ve LCD'deki metni bilgisayara geri bildirir.

## Bağlantı ve ayarlar

| | |
|---|---|
| ADC | ADC0, örnekleme dizisi 1, kanal AIN0 (PE3) |
| UART | UART0, PA0 (RX) / PA1 (TX), 9600 baud, 8N1 |
| LCD | RS: PB0, E: PB1, D4–D7: PB4–PB7 |

## LCD düzeni

- **Birinci satır:** saat (`SS:DD:SS`)
- **İkinci satır:** ilk 11 hane bilgisayardan gelen metin, 13.–16. haneler 4 basamaklı ADC değeri

## Mesaj biçimi

Bilgisayardan karta:

| Mesaj | Anlamı |
|---|---|
| `#SS:DD:SS` | Saati ayarlar |
| `?S` | Saati ister |
| `?A` | ADC değerini ister |
| `?ALL` | Saat, ADC ve metnin hepsini ister |
| `?M0` | LCD'deki metni siler |
| Diğer metinler | LCD'nin ikinci satırına yazılır (ilk 11 karakter) |

Karttan bilgisayara:

| Mesaj | Anlamı |
|---|---|
| `#SS:DD:SS` | Saat (her saniye) |
| `@NNNN` | ADC değeri (her 200 ms) |
| `$metin` | LCD'deki metin |
| `!UART`, `!SAAT`, `!KOMUT` | Hatalı veri, hatalı saat ya da bilinmeyen komut |

## Çalışma mantığı

- ADC her **50 ms**'de bir işlemciden tetiklenir. Dizi 1, aynı kanaldan 4 örnek alır; dördüncü örnekte kesme oluşur. Kesme fonksiyonu (`adckesmefonk`) 4 örneğin ortalamasını alır ve yeni değer olduğunu bildirir.
- Timer1 serbest çalışan bir sayaç olarak kullanılır ve programın milisaniye zaman tabanını oluşturur. Mesaj sonu (150 ms sessizlik), ADC ölçüm aralığı ve ADC gönderme aralığı bununla ölçülür.
- UART gönderimi ana döngüyü bekletmez: giden mesajlar 256 baytlık dairesel bir tampona yazılır ve UART FIFO'sunda yer oldukça gönderilir.
- Gelen karakterler 64 baytlık bir tampona toplanır. Mesaj CR/LF ile ya da 150 ms sessizlikle biter. UART hata bitleri de kontrol edilir.
- Saniye sayımı SysTick ile yapılır (16 MHz, 1 saniye).

## Bilgisayar programı (SharpDevelop, C#)

"SerialPortProgram" adlı C# Windows Forms programı kartla iki yönlü haberleşir.

| Form elemanı | Görevi |
|---|---|
| COM NO / Baudrate | Port ve hız. Baudrate 9600 değilse port açılmaz |
| PORT AÇ / PORT KAPAT | Portu 9600 8N1 ayarıyla açar ve kapatır. Bağlanınca karttan `?ALL` ile tüm durumu ister; pencere başlığında bağlantı durumu yazar |
| Gönderilecek veriler + veriyi gönder | Metni sonuna `\n` ekleyerek karta gönderir |
| Saati gönder | Bilgisayarın o anki saatini `#SS:DD:SS\n` olarak gönderir |
| Veriler | Kartın LCD'deki metin için gönderdiği `$metin` mesajını gösterir |
| LCD Saati | Karttan gelen `#SS:DD:SS` saatini gösterir |
| ADC | Karttan gelen `@NNNN` ADC değerini gösterir |

- `DataReceived` olayı arka planda çalışır; gelen parça `BeginInvoke` ile form tarafına aktarılır.
- Gelen karakterler bir tampona eklenir ve `\n` gelince mesaj tamamlanır. Böylece parça parça gelen veriler de doğru işlenir.
- Mesajın ilk karakterine göre ilgili kutu güncellenir. Saat `HH:mm:ss` biçiminde, ADC değeri 0–4095 aralığında doğrulanır. `!` ile gelen hata mesajları pencere başlığında gösterilir.

## Fotoğraf

Seri port programı ve LCD: ikinci satırda bilgisayardan gönderilen `AHMET ADC:` metni ve ADC değeri, birinci satırda bilgisayardan gönderilen saat. Programdaki ADC kutusu karttan gelen değeri gösteriyor. LCD'deki ADC değeri 50 ms'de bir, programa gönderilen değer 200 ms'de bir yenilendiği için fotoğrafta iki değer arasında küçük bir fark var (LCD'de `0359`, programda `0362`).

<p align="center">
  <b>Saat, metin ve ADC değeri: LCD ve seri port programı</b><br>
  <img src="images/adc_saat_uart.jpeg" alt="Saat, metin ve ADC değeri: LCD ve seri port programı" width="311">
</p>

## Kod

- Kart (Code Composer Studio): [main.c](main.c)
- Bilgisayar (SharpDevelop, C#): [pc_programi_sharpdevelop](pc_programi_sharpdevelop) — form kodu [MainForm.cs](pc_programi_sharpdevelop/MainForm.cs), çözüm dosyası `deneme2.sln`
