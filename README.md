# CPU Süreç Zamanlayıcı Simülasyonu (C)

Algoritma ve Programlama dersi grup ödevi kapsamında geliştirilen, tek çekirdekli bir CPU zamanlayıcısını **FCFS**, **SJF (Kesintisiz)** ve **Round Robin** algoritmalarıyla simüle eden C programıdır.

## Grup Üyeleri ve Görev Dağılımı

* **Talha Ayyıldız:** `sistemi_sifirla`, `ortalamalari_hesapla`, `fcfs_calistir`, `rr_calistir` fonksiyonları ve `main` / karşılaştırma bölümünün ortak geliştirilmesi
* **Erdal Talha Özen:** `blok_ekle`, `rapor_yazdir`, `sjf_calistir` fonksiyonları ve `main` / karşılaştırma bölümünün ortak geliştirilmesi

## Proje Kuralları ve Kısıtlamalar

* Yalnızca `<stdio.h>` kütüphanesi kullanılmıştır.
* `struct`, `malloc`/`free` ve izin verilmeyen ek global değişkenler kullanılmamıştır.
* Süreç verileri paralel diziler (`pid`, `gelis`, `cpu`, `kalan_cpu`, `bitis`, `donus`, `bekleme`) üzerinden yönetilmektedir[cite: 1].
* Her algoritmadan önce çalışma dizileri ve Gantt sayaçları sıfırlanır[cite: 1].

## Simüle Edilen Algoritmalar

1. **FCFS (First Come First Served):** Süreçler geliş zamanına göre (eşitlikte küçük süreç numarasına göre) sıralanır ve kesintisiz çalıştırılır[cite: 1].
2. **SJF (Shortest Job First - Kesintisiz):** CPU boşaldığında sisteme gelmiş ve tamamlanmamış süreçler arasından CPU süresi en kısa olan seçilir; eşitlikte geliş zamanı erken olan, o da eşitse süreç numarası küçük olan öncelik alır[cite: 1].
3. **Round Robin:** Süreçler `P1` ile `Pn` arasında dairesel turlarla gezilir; gelmiş ve bitmemiş süreçler en fazla `zaman_dilimi` kadar çalışır[cite: 1]. Bir turda hiçbir süreç çalışamazsa en erken geliş zamanına atlanıp boşta (`BOS`) bloğu eklenir[cite: 1].

## Derleme ve Çalıştırma

### GCC / MinGW ile

```bash
gcc cpu_zamanlayici.c -o cpu_zamanlayici
./cpu_zamanlayici
