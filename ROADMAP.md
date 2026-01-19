# SincanOs Yol Haritası (Roadmap)

## 📌 Kısa Vadeli Hedefler (v0.3 - GUI İyileştirmeleri)
- [ ] **Dosya Yöneticisi:** Dosyalara tıklayarak Not Defterinde açma özelliğinin tamamlanması.
- [ ] **Metin Editörü:** Not Defteri'ne klavye ile yazı yazma ve kaydetme özelliği.
- [ ] **Z-Order (Katmanlama):** Pencerelerin üst üste binme sırasının düzeltilmesi (Aktif pencerenin en öne gelmesi).
- [ ] **Paint Uygulaması:** Basit çizim aracı (Kalem, renk seçimi).

## 📅 Orta Vadeli Hedefler (v0.5 - Çekirdek Özellikleri)
- [ ] **Multitasking:** Basit Preemptive Multitasking (Aynı anda birden fazla pencerenin aktif çalışması).
- [ ] **Dinamik Bellek (Malloc):** Mevcut `kmalloc` sisteminin `free` destekli ve heap yönetimi olan versiyona dönüştürülmesi.
- [ ] **Double Buffering:** Ekran titremesini (flicker) tamamen yok etmek için Bellek Tamponlu çizim sistemi.

## 🚀 Uzun Vadeli Hedefler (v1.0 - Tam Sistem)
- [ ] **Dosya Sistemi:** FAT32 desteği ve Disk (Hard Drive) okuma/yazma.
- [ ] **Uygulama Formatı:** `.ELF` veya özel `.BIN` formatındaki programları diskten yükleyip çalıştırma.
- [ ] **Ağ (Network):** Basit Ethernet sürücüsü ve TCP/IP yığını.
- [ ] **Ses:** PC Speaker veya Sound Blaster sürücüsü.
