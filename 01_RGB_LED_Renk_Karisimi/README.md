# 01 – RGB LED Renk Karışımı

Kart üzerindeki RGB LED'in kırmızı, mavi ve yeşil renkleri aynı anda yakılarak ara renkler elde edilir. Program bu renkleri sonsuz döngüde sırayla gösterir.

## Çalışma mantığı

- Sistem saati PLL ile **40 MHz** yapılır.
- GPIO F portu açılır, **PF1 (kırmızı), PF2 (mavi), PF3 (yeşil)** pinleri çıkış yapılır. Kodda bu üç pinin maskesi `14` (`0b1110`) olarak yazılmıştır.
- Döngüde pinlere yazılan değerle renkler karıştırılır:

| Yazılan değer | Yanan LED'ler | Renk |
|---|---|---|
| `6` | Kırmızı + Mavi | Mor |
| `10` | Kırmızı + Yeşil | Sarı |
| `12` | Mavi + Yeşil | Camgöbeği |
| `14` | Kırmızı + Mavi + Yeşil | Beyaz |

- Her renk arasında `SysCtlDelay(10000000)` ile yaklaşık 0,75 saniye beklenir.

## Fotoğraflar

<table align="center">
  <tr>
    <th>Mor</th>
    <th>Sarı</th>
    <th>Camgöbeği</th>
  </tr>
  <tr>
    <td><img src="images/1_mor.jpeg" alt="Mor" width="225"></td>
    <td><img src="images/2_sari.jpeg" alt="Sarı" width="225"></td>
    <td><img src="images/3_camgobegi.jpeg" alt="Camgöbeği" width="225"></td>
  </tr>
</table>

<table align="center">
  <tr>
    <th>Beyaz</th>
    <th>Beyaz</th>
  </tr>
  <tr>
    <td><img src="images/4_beyaz.jpeg" alt="Beyaz" width="225"></td>
    <td><img src="images/5_beyaz_2.jpeg" alt="Beyaz" width="225"></td>
  </tr>
</table>

## Kod

[main.c](main.c)
