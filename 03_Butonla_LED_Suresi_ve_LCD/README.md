# 03 – Butonla LED Süresi Ayarı ve LCD'de Gösterme

Kart üzerindeki kırmızı LED sürekli yanıp söner. **SW1** butonu yanma/sönme süresini artırır, **SW2** butonu azaltır. Proje iki aşamada yapıldı:

1. **Sadece LED:** Süre butonlarla ayarlanır, LCD kullanılmaz → [main_led.c](main_led.c)
2. **LED + LCD:** Aynı program, o anki süreyi LCD'de de gösterir → [main_led_lcd.c](main_led_lcd.c)

## Bağlantı

| Eleman | Pin |
|---|---|
| Kırmızı LED | PF1 |
| SW1 (süreyi artırır) | PF4 |
| SW2 (süreyi azaltır) | PF0 |
| LCD RS / E (LCD'li sürüm) | PB0 / PB1 |
| LCD D4 – D7 (LCD'li sürüm) | PB4 – PB7 |

## Çalışma mantığı

- Sistem saati PLL ile **40 MHz** yapılır.
- Başlangıç süresi **500 ms**'dir. Her basışta süre **100 ms** değişir; en az **100 ms**, en çok **2000 ms** olabilir.
- Kırmızı LED seçilen süre kadar yanar, aynı süre kadar söner.
- PF0 pini kilitli (NMI) bir pin olduğu için önce `GPIO_LOCK_KEY` ile kilidi açılır, ayarı yapılabilir hale getirilir ve tekrar kilitlenir.
- İki butonda da dahili pull-up direnci açılır; butona basıldığında pin `0` okunur.
- LED beklerken butonlar da dinlenir: bekleme 10 ms'lik parçalara bölünür ve her parçadan sonra butonlar kontrol edilir.
- Buton arkı (debounce) için sayaç kullanılır: buton art arda 2 kez basılı okunursa basış kabul edilir. Buton bırakılmadan süre ikinci kez değişmez, yani her basış yalnızca bir adım sayılır.

### LCD'li sürümde eklenenler

- LCD 4-bit modda başlatılır. Birinci satıra `SURE:` yazılır, ikinci satırda süre `500 ms` biçiminde gösterilir.
- Süre değiştiğinde yalnızca ikinci satır güncellenir. Sayının sonuna boşluk eklenerek, 1000'den küçük bir sayıya inildiğinde eski basamağın ekranda kalması önlenir.

## Fotoğraflar

LCD'de görünen süre, kırmızı LED'in yanıp sönme süresidir: LED bu süre boyunca yanar, aynı süre boyunca söner. Fotoğraflar LCD'li sürümle çekildi.

<p align="center">
  <b>LED yanıp sönme süresi: 300 ms</b><br>
  <img src="images/1_300ms.jpeg" alt="LED yanıp sönme süresi 300 ms" width="414">
  <img src="images/2_300ms.jpeg" alt="LED yanıp sönme süresi 300 ms" width="406">
</p>

<p align="center">
  <b>LED yanıp sönme süresi: 700 ms</b><br>
  <img src="images/3_700ms.jpeg" alt="LED yanıp sönme süresi 700 ms" width="410">
  <img src="images/4_700ms.jpeg" alt="LED yanıp sönme süresi 700 ms" width="409">
</p>

<p align="center">
  <b>LED yanıp sönme süresi: 1000 ms</b><br>
  <img src="images/5_1000ms.jpeg" alt="LED yanıp sönme süresi 1000 ms" width="404">
  <img src="images/6_1000ms.jpeg" alt="LED yanıp sönme süresi 1000 ms" width="406">
</p>

## Kod

- Sadece LED: [main_led.c](main_led.c)
- LED + LCD: [main_led_lcd.c](main_led_lcd.c)
