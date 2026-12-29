# bmt-103-sube-1-grup-25-burs-almayan-ogrencilerin-tespit-programi
# Burs Almayan Öğrencileri Tespit Programı

C Programlama dersi **Dosyalar** konusu (Soru 19.55) kapsamında geliştirilen bu program, iki metin dosyasını karşılaştırarak bursunu elden teslim almayan öğrencileri ve toplam ödenmeyen burs tutarını otomatik olarak raporlar.

## Proje Ekibi (25. Grup)

| Öğrenci No | Ad Soyad |
| :--- | :--- |
| 26181617001 | Adem Taha Aydın |
| 26181617009 | Muhammet Halit Bilici |
| 26181616771 | Mustafa Ercüment Gözütok |

## Proje Amacı

Bir kurum aylık burs vereceği öğrencilerin TC kimlik numarası ve burs miktarlarını `burs.txt` dosyasında, burs ödemesini teslim alan öğrencilerin bilgilerini ise `verilen.txt` dosyasında tutmaktadır. Program bu iki dosyayı okuyup karşılaştırarak ödeme yapılmayan öğrencileri ve toplam ödenmeyen burs miktarını `almayan.txt` dosyasına kaydeder.

## Kullanılan Dosyalar

- `main.c`: Programın kaynak kodu.
- `burs.txt`: Burs verilecek öğrencilerin listesi (`TC_NO MIKTAR`).
- `verilen.txt`: Bursunu teslim alan öğrencilerin listesi (`TC_NO MIKTAR`).
- `almayan.txt`: Program tarafından oluşturulan ödenmeyen burslar ve toplam tutar çıktısı.
- `akis_semasi.png`: Programın akış şeması.
- `burs_projesi_sunum.pptx`: Proje sunumu.

## Kod Yapısı

- **`struct Ogrenci`**: Her öğrencinin TC kimlik numarasını (`long long`) ve burs miktarını (`double`) birlikte tutar.
- **`bursOku()` & `verilenOku()`**: İlgili dosyaları `"r"` modunda açar, dosya açılamazsa `-1` döndürür ve `MAX_KAYIT` (1000) sınırını aşmadan kayıtları belleğe aktarır.
- **`almayanlariYaz()`**: `const` dizileri karşılaştırır, eşleşmeyen öğrencileri `almayan.txt` dosyasına yazar ve toplam tutarı `double *toplam` pointer'ı üzerinden günceller.
- **`main()`**: Fonksiyonları sırasıyla çağırır, hata durumlarını kontrol eder ve toplam ödenmeyen tutarı terminale yazdırır.

## Derleme ve Çalıştırma

Programın çalışması için `burs.txt` ve `verilen.txt` dosyalarının `main.c` ile aynı klasörde bulunması gerekir.

```bash
gcc -Wall -Wextra main.c -o burs
./burs
