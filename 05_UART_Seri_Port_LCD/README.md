# 05 – UART ile Seri Port Haberleşmesi ve LCD

Bilgisayardaki seri port programından UART ile gönderilen metin LCD'nin ikinci satırında gösterilir. Bilgisayardan saat de gönderilebilir; gönderilen saat LCD'nin birinci satırında işlemeye başlar.

## Bağlantı ve ayarlar

| | |
|---|---|
| UART | UART0, PA0 (RX) / PA1 (TX), kartın USB sanal COM portu üzerinden |
| Hız | 9600 baud, 8 veri biti, parite yok, 1 stop biti (8N1) |
| LCD | RS: PB0, E: PB1, D4–D7: PB4–PB7 |

## Mesaj biçimi

| Bilgisayardan gelen | Kartın yaptığı |
|---|---|
| `#SS:DD:SS` (örnek: `#14:35:08`) | Saati ayarlar ve birinci satırda göstermeye başlar |
| Diğer metinler (örnek: `uart odev AHMET`) | İlk 16 karakteri ikinci satıra yazar |

## Çalışma mantığı

- Sistem saati 16 MHz'dir. Açılışta birinci satırda `--:--:--` görünür; bilgisayardan saat gelene kadar saat işlemez.
- Karakterler `UARTCharGetNonBlocking` ile beklemeden okunur ve bir tampona toplanır.
- Bir mesaj **CR/LF** ile ya da **150 ms** boyunca yeni karakter gelmemesiyle biter. Bu süre Timer0 tek seferlik (one-shot) modda kesme kullanılmadan ölçülür; her yeni karakterde zamanlayıcı yeniden başlatılır.
- `#` ile başlayan 9 karakterlik mesajlar saat olarak yorumlanır. Biçim ve aralıklar (saat 0–23, dakika ve saniye 0–59) kontrol edilir; hatalı saat mesajı yok sayılır.
- Kısa bir metin geldiğinde önceki metinden kalan karakterler boşlukla silinir. LCD'de gösterilemeyen karakterler boşluğa çevrilir.
- Saniye sayımı SysTick (1 saniye) ile yapılır.

## Bilgisayar programı (SharpDevelop, C#)

Karta veri göndermek için SharpDevelop'ta C# Windows Forms ile yazılmış seri port programı kullanılır.

| Form elemanı | Görevi |
|---|---|
| com no / baud rate | Bağlanılacak port (örnek: `COM4`) ve hız (`9600`) |
| port ac / PORT KAPAT | `SerialPort` nesnesini açar ve kapatır |
| giden veri + Gönder | Kutudaki metni olduğu gibi karta gönderir |
| gelen veri | Karttan gelen veriyi gösterir (`DataReceived` olayı, `Invoke` ile forma yazılır). Bu projede kart bilgisayara veri göndermediği için boş kalır |
| saat + Saat Gönder | Kutudaki saati `#SS:DD:SS\n` biçiminde karta gönderir |

## Fotoğraf

Seri port programından `19:03:00` saati ve `uart odev AHMET` metni gönderildi. LCD'nin birinci satırında saat işlemeye devam ediyor (fotoğrafta `19:03:12`), ikinci satırda gönderilen metin görünüyor.

<p align="center">
  <b>Bilgisayardan UART ile gönderilen saat ve metin LCD'de</b><br>
  <img src="images/uart_metin_ve_saat.jpeg" alt="Bilgisayardan UART ile gönderilen saat ve metin LCD'de" width="266">
</p>

## Kod

- Kart (Code Composer Studio): [main.c](main.c)
- Bilgisayar (SharpDevelop, C#): [pc_programi_sharpdevelop](pc_programi_sharpdevelop) — form kodu [MainForm.cs](pc_programi_sharpdevelop/MainForm.cs), çözüm dosyası `uart.sln`
