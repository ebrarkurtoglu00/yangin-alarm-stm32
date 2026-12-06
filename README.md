# Yangın Algılama ve Alarm Kontrol Sistemi (STM32)

STM32F103C8T6 (Blue Pill) üzerinde, analog duman ve sıcaklık sensörlerini her saniye okuyup
**Normal / Alarm / Fault** durumlarını belirleyen gömülü C yazılımı (STM32 HAL).

## Özellikler
- ADC1 + DMA ile 2 kanal analog okuma (PA0 duman, PA1 sıcaklık)
- TIM2 kesmesi ile 1 saniyelik güncelleme
- Yanlış alarm filtresi: eşik **art arda 3 ölçümde** aşılırsa alarm
- Sensör kopukluğu / geçersiz veri → **FAULT**
- Alarmda LED (PC13) ve buzzer (PB0)
- Harici butonla (PB12, EXTI) alarm sıfırlama; koşul sürerse alarmda kalır
- Sensör değerleri ve durum UART1'den (115200 8N1)
- `SIMULATION` anahtarı: donanım olmadan senaryo verisiyle çalışma

## Klasör yapısı
| Yol | İçerik |
|---|---|
| `firmware/yangin_alarm/` | STM32CubeIDE projesi (`.ioc` çevre birimi konfigürasyonu dahil) |
| `firmware/yangin_alarm/Core/Src/fire_logic.c` | Durum makinesi ve alarm mantığı (donanımdan bağımsız) |
| `firmware/yangin_alarm/Core/Src/sensor_sim.c` | Simüle sensör senaryoları |
| `test/pc_test.c` | Mantığın bilgisayarda testi |
| `test/test_cikti.txt` | Test çıktısı (24/24 başarılı) |
| `docs/` | Teknik doküman ve bağlantı şeması |

## Derleme
STM32CubeIDE 1.18.1 ile `firmware/yangin_alarm` projesini açıp derleyin.
Gerçek ADC verisi için `main.c` içinde `#define SIMULATION 0` yapın.

## PC testi
```
gcc -I firmware/yangin_alarm/Core/Inc test/pc_test.c \
    firmware/yangin_alarm/Core/Src/fire_logic.c \
    firmware/yangin_alarm/Core/Src/sensor_sim.c -o pc_test
./pc_test
```
Beklenen sonuç: `Sonuc: 24/24 adim basarili`

## Bağlantı şeması
![Bağlantı şeması](docs/baglanti_semasi.png)

## Eşik değerleri
| Parametre | Değer |
|---|---|
| Geçerli ADC aralığı | 50 – 4050 |
| Duman alarm eşiği | %60 |
| Sıcaklık alarm eşiği | 57,0 °C |
| Alarm doğrulama | 3 ardışık ölçüm |

Ayrıntılar: `docs/Teknik_Dokuman.pdf`

---
Ebrar Kurtoğlu · Gömülü Yazılım Teknik Değerlendirme
