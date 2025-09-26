# LowLevelKeyboardHook

This project demonstrates how to set a low-level keyboard hook in Windows to understand keyboard input events.

## Genel Yapı

Çözüm iki ana dosyadan oluşur:

* **LowLevelKeyboardHook.cpp**: Uygulamanın giriş noktası ve tüm hook mantığını içerir. `main` fonksiyonu düşük seviye klavye hook'unu kaydeder ve Windows mesaj döngüsünü çalıştırır. `HookCallback` fonksiyonu, tuş basma/bırakma olaylarını yakalar ve `KBDLLHOOKSTRUCT` üzerinden gelen verileri çözümler.
* **LowLevelKeyboardHook.vcxproj / .filters**: Visual Studio proje yapılandırmasıdır ve kaynak dosyalarını, derleme hedeflerini ve filtreleri tanımlar.

## Bilinmesi Gereken Önemli Noktalar

* `SetWindowsHookEx` çağrısı `WH_KEYBOARD_LL` ile yapılır; bu, tüm sistem için düşük seviyeli klavye olaylarını yakalar. Hook başarılı olmazsa `_hook` değeri `NULL` döner; gerçek projede hata kontrolü eklenmesi gerekir.
* `HookCallback`, `KBDLLHOOKSTRUCT` içindeki `vkCode` ve `scanCode` değerlerini kullanarak `ToUnicodeEx` ile karakter çözümler ve `WM_KEYDOWN`/`WM_KEYUP` mesajlarına göre çıktı verir. Kod şu anda yalnızca ASCII'ye dönüşebilen tek karakterleri yazdırır.
* Mesaj döngüsü `GetMessage` ve `PeekMessage` kullanır; bu sayede uygulama kapatılana kadar hook aktif kalır.

## Bir Sonraki Adımda Öğrenilmesi Gerekenler

* **Hata Yönetimi ve Kaynak Temizliği**: `SetWindowsHookEx` çağrısının sonucunu kontrol etmek ve uygulama kapanırken `UnhookWindowsHookEx` ile hook'u kaldırmak gerekir.
* **Genişletilmiş Girdi Desteği**: Farklı klavye düzenleri, kombine tuşlar (Ctrl, Alt, Shift) ve özel tuşlar için davranışın nasıl düzenleneceğini inceleyin.
* **Mesaj Döngüsü ve Threading**: Hook'un mesaj döngüsü ile ilişkisini, ayrı thread'lerde hook çalıştırmanın etkilerini ve GUI uygulamalarıyla entegrasyonu araştırın.
* **Güvenlik ve İzinler**: Düşük seviyeli hook'ların güvenlik politikaları, imzalama gereksinimleri ve antivirüs/Windows Defender etkileşimleri hakkında bilgi edinin.

Bu temel bilgiler, projeyi genişletmeye veya gerçek dünya uygulamalarına entegre etmeye hazırlanırken iyi bir başlangıç noktası sağlar.
