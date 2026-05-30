# C++ SFML Tic-Tac-Toe (Dönem Projesi)

Bu proje, Yazılım Mühendisliği, Programlama II dersi dönem proje ödevi için, C++ ve SFML 3 kütüphanesi kullanılarak geliştirilmiş bir Tic-Tac-Toe oyunudur.

## 🚀 Oyunun Özellikleri ve Modlar

Oyun klasik Tic-Tac-Toe kurallarının ötesine geçerek oyunculara farklı stratejik modlar sunar:

* **Normal Mod:** Hata yapabilen, eğlenceli bir yapay zekaya karşı oynanır.
* **Impossible Mod:**  geleceği öngören ve "yenilmesi matematiksel olarak imkansız" olan yapay zeka modudur.
* **Ghost Mod:** Ekranda her oyuncunun sadece 3 taşı bulunabilir. 4. taş konulduğunda, en eski (ilk konulan) taş tahtadan silinir. Silinmeden hemen önce taşlar saydamlaşarak oyuncuya ipucu verir. Hafızaya dayalı stratejik bir moddur.
* **Play a Friend:** İki kişinin aynı cihaz üzerinden sırayla oynamasına olanak tanır.
* **Ayarlar (Settings):** Dinamik FPS kontrolü (30/60) ve Dil (TR/EN) seçenekleri içerir.

## Proje Yapısı
* `include/` -> Başlık (.hpp) dosyaları.
* `src/` -> Kaynak (.cpp) dosyaları.
* `assets/` -> Pikselli retro fontlar ve doku (texture) dosyaları.

## Kurulum ve Derleme
Proje `CMake` kullanılarak yapılandırılmıştır. SFML 3 kütüphanesinin bilgisayarınızda kurulu olması gerekmektedir.