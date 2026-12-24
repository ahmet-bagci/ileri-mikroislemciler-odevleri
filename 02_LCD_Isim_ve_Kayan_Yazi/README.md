# 02 – LCD'de İsim ve Kayan Yazı

16x2 karakter LCD 4-bit modda sürülür. Önce ad soyad ve öğrenci numarası ortalanarak yazılır, ardından ikinci satırda **MIKROISLEMCI** yazısı sağdan sola sürekli kayar.

## Bağlantı

| LCD | Kart |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4 – D7 | PB4 – PB7 |

## Çalışma mantığı

1. Sistem saati **40 MHz** yapılır, GPIO B portu açılır ve LCD pinleri çıkış olarak ayarlanır.
2. `LCD_Baslat()` fonksiyonu LCD'yi başlatır: üç kez `0x30`, ardından `0x20` gönderilerek 4-bit moda geçilir; sonra `0x28` (4-bit, 2 satır, 5x8), `0x0C` (ekran açık, imleç kapalı), `0x06` (imleç sağa ilerler) ve ekran temizleme komutları gönderilir.
3. Her bayt iki parça (önce üst 4 bit, sonra alt 4 bit) halinde gönderilir. `RS = 0` komut, `RS = 1` veri (karakter) anlamına gelir; her parçadan sonra `E` pinine kısa bir darbe verilir.
4. Birinci satıra ad soyad, ikinci satıra öğrenci numarası ortalanarak yazılır. İmleç kısa süre açılıp kapatılır, ekran bir kez sola ve sağa kaydırılır. Bu ilk görüntü yaklaşık 3 saniye ekranda kalır.
5. Ekran temizlenir ve sonsuz döngüde **MIKROISLEMCI** yazısı ikinci satırda 200 ms aralıklarla sağdan sola kaydırılır. Her adımda 16 sütun yeniden yazılır; yazının dışında kalan sütunlara boşluk basılır.

## Fotoğraflar

<p align="center">
  <b>İsim ve numara</b><br>
  <img src="images/1_isim_ve_numara.jpeg" alt="İsim ve numara" width="413">
</p>

<p align="center">
  <b>Kayan yazı</b><br>
  <img src="images/2_kayan_yazi_giris.jpeg" alt="Kayan yazı" width="413">
  <img src="images/4_kayan_yazi_cikis.jpeg" alt="Kayan yazı" width="404">
</p>

<p align="center">
  <b>Kayan yazı: MIKROISLEMCI</b><br>
  <img src="images/3_kayan_yazi_orta.jpeg" alt="Kayan yazı: MIKROISLEMCI" width="400">
</p>

## Kod

[main.c](main.c)
