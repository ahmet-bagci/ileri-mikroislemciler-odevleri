# 04 – LCD Dijital Saat

LCD'nin birinci satırında `SS:DD:SS` biçiminde işleyen bir saat, ikinci satırında isim gösterilir.

## Çalışma mantığı

- Sistem saati olarak kartın **16 MHz** kristali PLL kullanılmadan seçilir.
- Başlangıç saati, programın derlendiği andaki bilgisayar saatinden alınır (`__TIME__` makrosu). Böylece karta yüklendiğinde saat güncel değerden başlar.
- **SysTick** zamanlayıcısının periyodu 16.000.000 yapılır; 16 MHz'de bu tam **1 saniye** eder.
- Ana döngüde SysTick'in `COUNT` bayrağı kontrol edilir. Bayrak her kalktığında saniye bir artırılır; 60 saniyede dakika, 60 dakikada saat artar, 24'te saat sıfırlanır.
- Her saniye sadece birinci satırdaki saat yeniden yazılır. İkinci satıra bir kez isim yazılır.
- LCD, önceki ödevlerdeki gibi 4-bit modda sürülür (RS: PB0, E: PB1, D4–D7: PB4–PB7).

## Fotoğraf

<p align="center">
  <b>LCD dijital saat: üst satırda işleyen saat, alt satırda isim</b><br>
  <img src="images/lcd_saat.jpeg" alt="LCD dijital saat" width="352">
</p>

## Kod

[main.c](main.c)
