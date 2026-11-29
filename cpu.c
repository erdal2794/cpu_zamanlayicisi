#include <stdio.h>

#define MAX_SUREC 50
#define MAX_BLOK 200

/*
 * Global diziler ve sayaclar:
 * Gantt semasi bloklarini (hangi surec, baslangic, bitis) ve sayaclarini tutar.
 * Her algoritmadan once sifirlanarak yeniden kullanilir.
 */
int gantt_pid[MAX_BLOK];      /* Bloktaki surec no (0 ise BOS) */
int gantt_bas[MAX_BLOK];      /* Blok baslangic zamani */
int gantt_bit[MAX_BLOK];      /* Blok bitis zamani */
int gantt_sayisi = 0;         /* Toplam Gantt blok sayisi */
int baglam_degisimi = 0;      /* Baglam degisimi sayaci */

/*
 * Yazan: Talha Ayyildiz
 * Gorevi: Her algoritmadan once gecici calisma dizilerini ve Gantt sayaclarini sifirlar.
 */
void sistemi_sifirla(int n, int cpu_orijinal[], int kalan_cpu[],
                     int bitis[], int donus[], int bekleme[], int tamamlandi[]) {
    int i;
    for (i = 0; i < n; i++) {
        kalan_cpu[i] = cpu_orijinal[i];
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
        tamamlandi[i] = 0;
    }
    gantt_sayisi = 0;
    baglam_degisimi = 0;
}

/*
 * Yazan: Erdal Talha Ozen
 * Gorevi: Gantt semasina yeni blok ekler ve baglam degisimi kuralina gore sayaci gunceller.
 */
void blok_ekle(int pid, int baslangic, int bitis_zamani) {
    /* static lokal degisken:
     * Kapsami (scope) sadece bu fonksiyondur ama omru (lifetime) program boyunca surer.
     * Son calisan surec numarasini algoritmalar arasi hatirlamak icin tutulur. */
    static int son_calisan_pid = -1;

    if (baslangic == bitis_zamani) {
        return;
    }

    if (gantt_sayisi == 0) {
        son_calisan_pid = -1;
    }

    gantt_pid[gantt_sayisi] = pid;
    gantt_bas[gantt_sayisi] = baslangic;
    gantt_bit[gantt_sayisi] = bitis_zamani;
    gantt_sayisi++;

    /* Ilk surec ve BOS (0) bloklari sayilmaz.
     * Onceki surec varsa ve farkli bir surece gecildiyse baglam degisimi 1 artar. */
    if (pid != 0) {
        if (son_calisan_pid != 0 && son_calisan_pid != -1 && son_calisan_pid != pid) {
            baglam_degisimi++;
        }
        son_calisan_pid = pid;
    }
}

/*
 * Yazan: Talha Ayyildiz
 * Gorevi: Donus ve bekleme surelerini hesaplar; ortalamalari pointer parametrelerle dondurur.
 */
void ortalamalari_hesapla(int n, int gelis[], int cpu[], int bitis[],
                          int donus[], int bekleme[],
                          double *ort_bekleme, double *ort_donus) {
    int i;
    int toplam_bekleme = 0;
    int toplam_donus = 0;

    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
        toplam_donus += donus[i];
        toplam_bekleme += bekleme[i];
    }

    /* Degerleri return yerine pointer ile disaridaki degiskenlere yazariz */
    *ort_bekleme = (double)toplam_bekleme / n;
    *ort_donus = (double)toplam_donus / n;
}

/*
 * Yazan: Erdal Talha Ozen
 * Gorevi: Gantt semasini (her satirda en fazla 6 blok), sonuc tablosunu ve ozeti ekrana yazar.
 */
void rapor_yazdir(const char *algoritma_adi, int n, int pid[], int gelis[],
                  int cpu[], int bitis[], int donus[], int bekleme[],
                  double ort_bekleme, double ort_donus) {
    int i;

    printf("\n=== %s ===\n", algoritma_adi);
    printf("Gantt Semasi:\n");
    for (i = 0; i < gantt_sayisi; i++) {
        if (gantt_pid[i] == 0) {
            printf("[BOS %d-%d] ", gantt_bas[i], gantt_bit[i]);
        } else {
            printf("[P%d %d-%d] ", gantt_pid[i], gantt_bas[i], gantt_bit[i]);
        }

        /* Her satirda en fazla 6 blok */
        if ((i + 1) % 6 == 0) {
            printf("\n");
        }
    }
    if (gantt_sayisi % 6 != 0) {
        printf("\n");
    }

    printf("\nSurec | Gelis | CPU | Bitis | Donus | Bekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%-4d | %-5d | %-3d | %-5d | %-5d | %-7d\n",
               pid[i], gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }

    printf("\nOrtalama Bekleme Suresi: %.2f\n", ort_bekleme);
    printf("Ortalama Donus Suresi : %.2f\n", ort_donus);
    printf("Baglam Degisimi Sayisi : %d\n", baglam_degisimi);
}

/*
 * Yazan: Talha Ayyildiz
 * Gorevi: FCFS (First Come First Served) zamanlama algoritmasini calistirir.
 */
void fcfs_calistir(int n, int pid[], int gelis[], int cpu[],
                   int bitis[], int donus[], int bekleme[],
                   double *ort_bekleme, double *ort_donus) {
    int i, j;
    int sira[MAX_SUREC];
    int gecici;
    int saat = 0;

    /* Surec indekslerini gelis zamanina, esitse kucuk pid'ye gore sirala */
    for (i = 0; i < n; i++) {
        sira[i] = i;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            int a = sira[i];
            int b = sira[j];
            if (gelis[b] < gelis[a] || (gelis[b] == gelis[a] && pid[b] < pid[a])) {
                gecici = sira[i];
                sira[i] = sira[j];
                sira[j] = gecici;
            }
        }
    }

    for (i = 0; i < n; i++) {
        int idx = sira[i];
        if (saat < gelis[idx]) {
            blok_ekle(0, saat, gelis[idx]);
            saat = gelis[idx];
        }
        blok_ekle(pid[idx], saat, saat + cpu[idx]);
        saat += cpu[idx];
        bitis[idx] = saat;
    }

    ortalamalari_hesapla(n, gelis, cpu, bitis, donus, bekleme, ort_bekleme, ort_donus);
    rapor_yazdir("FCFS", n, pid, gelis, cpu, bitis, donus, bekleme, *ort_bekleme, *ort_donus);
}

/*
 * Yazan: Erdal Talha Ozen
 * Gorevi: Kesintisiz SJF (Shortest Job First) zamanlama algoritmasini calistirir.
 */
void sjf_calistir(int n, int pid[], int gelis[], int cpu[],
                  int bitis[], int donus[], int bekleme[],
                  double *ort_bekleme, double *ort_donus) {
    int tamamlandi[MAX_SUREC] = {0};
    int bitti_sayisi = 0;
    int saat = 0;

    while (bitti_sayisi < n) {
        int secilen = -1;
        int i;

        /* Gelmis ve bitmemis surecler arasindan en kisa CPU suresini sec */
        for (i = 0; i < n; i++) {
            if (!tamamlandi[i] && gelis[i] <= saat) {
                if (secilen == -1) {
                    secilen = i;
                } else if (cpu[i] < cpu[secilen]) {
                    secilen = i;
                } else if (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) {
                    secilen = i;
                } else if (cpu[i] == cpu[secilen] && gelis[i] == gelis[secilen] && pid[i] < pid[secilen]) {
                    secilen = i;
                }
            }
        }

        /* Hic surec gelmemisse en erken gelis zamanina atla ve BOS blok ekle */
        if (secilen == -1) {
            int en_erken = -1;
            for (i = 0; i < n; i++) {
                if (!tamamlandi[i]) {
                    if (en_erken == -1 || gelis[i] < en_erken) {
                        en_erken = gelis[i];
                    }
                }
            }
            blok_ekle(0, saat, en_erken);
            saat = en_erken;
        } else {
            blok_ekle(pid[secilen], saat, saat + cpu[secilen]);
            saat += cpu[secilen];
            bitis[secilen] = saat;
            tamamlandi[secilen] = 1;
            bitti_sayisi++;
        }
    }

    ortalamalari_hesapla(n, gelis, cpu, bitis, donus, bekleme, ort_bekleme, ort_donus);
    rapor_yazdir("SJF (Kesintisiz)", n, pid, gelis, cpu, bitis, donus, bekleme, *ort_bekleme, *ort_donus);
}

/*
 * Yazan: Talha Ayyildiz
 * Gorevi: Round Robin zamanlama algoritmasini verilen zaman dilimine gore calistirir.
 */
void rr_calistir(int n, int pid[], int gelis[], int cpu[], int kalan_cpu[],
                 int zaman_dilimi, int bitis[], int donus[], int bekleme[],
                 double *ort_bekleme, double *ort_donus) {
    int bitti_sayisi = 0;
    int saat = 0;

    while (bitti_sayisi < n) {
        int i;
        int turda_calisan_var = 0;

        /* P1'den Pn'ye sirayla dairesel tur */
        for (i = 0; i < n; i++) {
            if (kalan_cpu[i] > 0 && gelis[i] <= saat) {
                int calisma_suresi;
                turda_calisan_var = 1;

                if (kalan_cpu[i] > zaman_dilimi) {
                    calisma_suresi = zaman_dilimi;
                } else {
                    calisma_suresi = kalan_cpu[i];
                }

                blok_ekle(pid[i], saat, saat + calisma_suresi);
                saat += calisma_suresi;
                kalan_cpu[i] -= calisma_suresi;

                if (kalan_cpu[i] == 0) {
                    bitis[i] = saat;
                    bitti_sayisi++;
                }
            }
        }

        /* Bir turda hicbir surec calismadiysa en erken gelise atla ve BOS ekle */
        if (!turda_calisan_var) {
            int en_erken = -1;
            for (i = 0; i < n; i++) {
                if (kalan_cpu[i] > 0) {
                    if (en_erken == -1 || gelis[i] < en_erken) {
                        en_erken = gelis[i];
                    }
                }
            }
            blok_ekle(0, saat, en_erken);
            saat = en_erken;
        }
    }

    ortalamalari_hesapla(n, gelis, cpu, bitis, donus, bekleme, ort_bekleme, ort_donus);
    rapor_yazdir("Round Robin", n, pid, gelis, cpu, bitis, donus, bekleme, *ort_bekleme, *ort_donus);
}

/*
 * Yazan: Talha Ayyildiz ve Erdal Talha Ozen (Birlikte)
 * Gorevi: Girdileri okur, uc algoritmayi sirayla calistirir ve ortalama bekleme suresine gore karsilastirir.
 */
int main(void) {
    int n, zaman_dilimi;
    int pid[MAX_SUREC], gelis[MAX_SUREC], cpu[MAX_SUREC];
    int kalan_cpu[MAX_SUREC], bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC];
    int tamamlandi[MAX_SUREC];
    double fcfs_ort_bek = 0.0, fcfs_ort_don = 0.0;
    double sjf_ort_bek = 0.0, sjf_ort_don = 0.0;
    double rr_ort_bek = 0.0, rr_ort_don = 0.0;
    int i;

    printf("Surec sayisini giriniz (en fazla %d): ", MAX_SUREC);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_SUREC) {
        printf("Gecersiz surec sayisi.\n");
        return 1;
    }

    /* Surec numaralarini sirali (1..n) aliyoruz; paralel diziler ayni indekste eslesir */
    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("P%d gelis zamani ve CPU suresi: ", pid[i]);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Round Robin zaman dilimini (quantum) giriniz: ");
    scanf("%d", &zaman_dilimi);
    if (zaman_dilimi <= 0) {
        printf("Zaman dilimi pozitif olmalidir.\n");
        return 1;
    }

    /* 1. FCFS */
    sistemi_sifirla(n, cpu, kalan_cpu, bitis, donus, bekleme, tamamlandi);
    fcfs_calistir(n, pid, gelis, cpu, bitis, donus, bekleme, &fcfs_ort_bek, &fcfs_ort_don);

    /* 2. SJF */
    sistemi_sifirla(n, cpu, kalan_cpu, bitis, donus, bekleme, tamamlandi);
    sjf_calistir(n, pid, gelis, cpu, bitis, donus, bekleme, &sjf_ort_bek, &sjf_ort_don);

    /* 3. Round Robin */
    sistemi_sifirla(n, cpu, kalan_cpu, bitis, donus, bekleme, tamamlandi);
    rr_calistir(n, pid, gelis, cpu, kalan_cpu, zaman_dilimi, bitis, donus, bekleme, &rr_ort_bek, &rr_ort_don);

    /* Karsilastirma (Esitlikte: FCFS -> SJF -> Round Robin) */
    printf("\n=== ALGORITMA KARSILASTIRMASI (Ortalama Bekleme Suresi) ===\n");
    printf("FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n",
           fcfs_ort_bek, sjf_ort_bek, rr_ort_bek);

    if (fcfs_ort_bek <= sjf_ort_bek && fcfs_ort_bek <= rr_ort_bek) {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: FCFS (%.2f)\n", fcfs_ort_bek);
    } else if (sjf_ort_bek <= fcfs_ort_bek && sjf_ort_bek <= rr_ort_bek) {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: SJF (%.2f)\n", sjf_ort_bek);
    } else {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: Round Robin (%.2f)\n", rr_ort_bek);
    }

    return 0;
}