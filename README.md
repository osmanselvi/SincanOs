# SincanOs: 32-bit Grafik İşletim Sistemi

SincanOs, x86 mimarisi üzerinde çalışan, eğitim amaçlı geliştirilmiş, grafik arayüzlü (GUI) bir işletim sistemi çekirdeğidir.

## 🚀 Özellikler

### Çekirdek ve Sistem
*   **Mimari:** x86 32-bit Protected Mode
*   **Bootloader:** GRUB (Multiboot uyumlu)
*   **Dil:** C ve Assembly (NASM)
*   **Giriş/Çıkış:** VGA Sürücüsü, PS/2 Klavye ve Fare Sürücüsü
*   **Dosya Sistemi:** RAM Disk tabanlı basit dosya sistemi

### 🖥️ Grafik Arayüz (GUI)
*   **Çözünürlük:** 640x480 VGA (Mode 12h), 16 Renk
*   **Pencere Yöneticisi:**
    *   Sürüklenebilir Pencereler
    *   Pencere Kapatma ve Taşıma
    *   İçerik Çizimi (Saat, Dosya Listesi)
*   **Masaüstü:**
    *   Arkaplan (Cyan)
    *   Tıklanabilir Masaüstü İkonları (Oyun Başlatıcılar)
    *   Gelişmiş Fare İmleci (Arkaplanı koruyan akıllı çizim)

### 🎮 Uygulamalar
1.  **Terminal (Shell):** Komut satırı arayüzü (`help`, `ls`, `clear`, vb.)
2.  **Dosya Yöneticisi:** Sistemdeki dosyaları listeler.
3.  **Snake (Yılan) Oyunu:** Grafik tabanlı, klavye kontrollü.
4.  **Pong Oyunu:** Grafik tabanlı klasik tenis oyunu.
5.  **Not Defteri:** Temel metin görüntüleyici.
6.  **Saat:** Gerçek zamanlı sistem saati (RTC).

## �️ Kurulum ve Derleme

Gerekli araçlar: `gcc`, `nasm`, `make`, `xorriso`, `qemu-system-i386`.

```bash
# Kaynak kodları temizle
make clean

# Derle ve İmaj Oluştur
make

# QEMU ile Çalıştır
make run
```

## 🖱️ Kullanım Rehberi

Sistem açıldığında **Komut Satırı (Shell)** sizi karşılar.

*   `HELP` : Komutları listeler.
*   `LS` : Dosyaları listeler.
*   `WIN` : **Grafik Arayüzü (GUI) Başlatır.**

### GUI Kullanımı
*   **Fare:** İmleci hareket ettirir. Sol tık ile etkileşim sağlar.
*   **Pencereler:** Başlık çubuğundan tutup **sürükleyin**. Sağ üstteki **[X]** ile kapatın.
*   **İkonlar:** Masaüstündeki "Pong" veya "Snake" ikonlarına tıklayarak oyunları başlatın.
*   **Çıkış:** Oyunlardan çıkmak için `ESC` veya `Q` tuşunu kullanın. Oyun bitince tekrar masaüstüne dönersiniz.
