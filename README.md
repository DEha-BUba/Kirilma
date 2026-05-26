Işın Kırılma Simülasyonu (Snell Yasası)
Proje Açıklaması

Bu proje, ışığın farklı ortamlardaki davranışını (kırılma ve tam yansıma) Snell Yasası temel alınarak simüle eden bir görselleştirme uygulamasıdır. SFML kullanılarak geliştirilmiştir.

Işının iki farklı ortam arasındaki kırılma, yansıma ve kritik açı durumları gerçek zamanlı olarak görselleştirilir.

Amaç

Bu proje, Türkiye ortaokul 7. sınıf fen bilimleri 5. ünite konularına yardımcı olmak amacıyla hazırlanmıştır.
Ayrıca fiziksel olayların görsel olarak daha kolay anlaşılmasını hedefler.

Özellikler
Snell Yasası ile ışık kırılması simülasyonu
Tam yansıma (kritik açı) sistemi
İki farklı ortam (n1 / n2)
Geliş açısının kullanıcı tarafından değiştirilmesi
Kritik açı hesaplama
Gerçek zamanlı ışın çizimi
İnteraktif giriş sistemi
Bilgi paneli (yapımcı / sınıf bilgisi)
Kullanılan Teknolojiler
C++
SFML (Graphics Library)
Trigonometri ve optik yasalar
Fiziksel Temel
Snell Yasası

n₁ · sin(θ₁) = n₂ · sin(θ₂)

Kritik Açı

n₁ > n₂ durumunda oluşur:

sin(θc) = n₂ / n₁

Kullanım
Programı başlat
Sol panelden değerleri seç:
n1 (kırılma indisi)
n2 (kırılma indisi)
geliş açısı
Tıklayarak değer gir
ENTER ile onayla
Simülasyon otomatik güncellenir
Kontroller
Mouse
Tıklama → Değer seçimi
Klavye
Sayı girme → Veri girişi
ENTER → Onay
ESC → Çıkış
Bilgi Paneli

Sağ alt köşedeki i butonu ile açılır.

İçerik
Yapımcı: Deha Kaan Togan
Sınıf: 7/D
Yapım Yılı: 2026
Notlar
Eğitim amaçlı geliştirilmiştir
Optik olayların görselleştirilmesini sağlar
Sınıf bilgisi ileride değişebilir
Gereksinimler
C++17 veya üzeri
SFML 2.x
Derleme
g++ main.cpp -o simulation -lsfml-graphics -lsfml-window -lsfml-system