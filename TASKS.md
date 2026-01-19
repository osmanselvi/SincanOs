# Görevler ve Yapılacaklar Listesi

## 🐞 Bilinen Hatalar (Bugs)
*   **Titreme (Flicker):** Pencereler sürüklenirken veya kapanırken ekran anlık olarak masaüstü rengine boyanıp tekrar çiziliyor. (Çözüm: Double Buffering veya Dirty Rectangles).
*   **Fare Takılması:** Çok hızlı hareketlerde fare imleci bazen arkasındaki görüntüyü yanlış restore edebiliyor (Nadir).
*   **Shell Dönüşü:** GUI'den çıkıp terminale dönüldüğünde klavye bazen ilk karakteri yutabiliyor.

## 📝 Öncelikli Görevler
1.  `window.c` içinde dosya listesi (File Manager) tıklama koordinatlarının hesaplanması.
2.  `fs.c` içinde `fs_get_content` fonksiyonunun GUI ile tam entegrasyonu.
3.  `keyboard.c` içindeki scancode haritasının Türkçe Q Klavye karakterlerini tam desteklemesi (Ş, İ, Ğ vb. eksik).
4.  `kernel.c` içindeki `return_to_gui` mantığının diğer oyunlar (Nadit - GUI version) için de uygulanması.

## 🎨 İstenen Özellikler
*   Masaüstüne sağ tık menüsü (Arkaplan rengi değiştirme, Yenileme).
*   Pencerelerin sağ alt köşesinden boyutlandırılması (Resize).
*   Görev Çubuğu (Taskbar) ve Başlat Menüsü benzeri yapı.
