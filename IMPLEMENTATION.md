# Teknik Uygulama Detayları

## 1. VGA Sürücüsü (Mode 12h)
Sistem standart VGA 640x480 16 Renk modunda çalışır. Bu mod "Planar" bellek yapısına sahiptir.
*   **Adres:** 0xA0000
*   **Planar Yapı:** Her piksel 4 farklı bellek düzlemine (Plane) dağıtılmıştır. Bir piksel yazmak için `Graphics Controller` registerları kullanılarak ilgili bit maskelenir ve Latch mekanizması ile yazılır.
*   **Yazı Tipi:** 8x16 boyutunda Bitmap font (`font.h`) kullanılır.

## 2. Fare Sürücüsü (PS/2)
`drivers/mouse.c` içinde implemented edilmiştir.
*   **Interrupt (IRQ12):** Fare verisi her geldiğinde `mouse_callback` tetiklenir.
*   **Software Cursor:** Donanımsal imleç olmadığı için, imleç VGA belleğine yazılım tarafından çizilir.
*   **Arkaplan Koruma:** İmleç çizilmeden önce altındaki pikseller (`get_pixel` ile) okunup bir buffer'a saklanır. İmleç hareket edince eski konum restore edilir.

## 3. Pencere Yöneticisi (GUI)
`gui/window.c` dosyası tüm pencere ve ikon yönetimini yapar.
*   **Yapı:** `Window` struct'ı (x, y, w, h, title, active, dragging).
*   **Döngü:** `gui_update()` fonksiyonu sürekli çağrılır. Fare koordinatlarına göre tıklama, sürükleme ve kapatma işlemlerini yönetir.
*   **Atomik Çizim:** Ekran yenilenirken (`draw_windows`), fare interrupt'ının araya girip ekranı bozmaması için `CLI` (Clear Interrupts) ve `STI` (Set Interrupts) komutları ile işlem atomik yapılır.

## 4. Kernel Döngüsü
`kernel.c` içinde ana döngü şöyledir:
1.  **Shell Modu:** Komut bekler.
2.  **WIN Komutu:** `run_gui` bayrağını açar.
3.  **GUI Modu:** `gui_update` döngüsüne girer.
4.  **Uygulama Başlatma:** İkona tıklanınca GUI döngüsünden çıkar (`return_to_gui` bayrağını set eder) ve oyunu (`start_snake_example`) başlatır.
5.  **Dönüş:** Oyun bitince `return_to_gui` bayrağı kontrol edilir ve tekrar GUI başlatılır.
