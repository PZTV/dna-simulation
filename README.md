# DNA Genetik Veri Yapıları Ödev

Bu proje, **C++ ve MinGW** kullanılarak veri yapıları dersi için geliştirilmiş bir DNA simulasyonu ödevidir. Programda bağlı listeler ile **gen**, **kromozom** ve **DNA** işlemleri yapılmaktadır.  

## Özellikler
- Dosyadan kromozom okuma (`Dna.txt`)
- Çaprazlama işlemi
- Mutasyon işlemi
- Otomatik işlemler (`Islemler.txt`)
- Ekrana yazdırma
- Büyük dosyaları destekler
- `makefile` ile derleme

## Klasör Yapısı
- `src/` → Kaynak dosyalar (.cpp)  
- `include/` → Başlık dosyaları (.h)  
- `lib/` → Nesne dosyaları (.o)  
- `bin/` → Çalıştırılabilir dosyalar (.exe)  
- `doc/` → Rapor (PDF)  
- `benioku.txt` → Ek açıklamalar  

## Derleme
```bash
mingw32-make
