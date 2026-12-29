#include <stdio.h>

#define MAX_KAYIT 1000
// Dosya adlarini tek noktadan yonetmek icin tanimlanan sabitler
#define BURS_DOSYA "burs.txt"
#define VERILEN_DOSYA "verilen.txt"
#define ALMAYAN_DOSYA "almayan.txt"

// Her ogrencinin TC kimlik numarasini ve burs miktarini tutan yapi
struct Ogrenci {
    long long tc;
    double miktar;
};

// burs.txt dosyasini en fazla kapasite kadar okuyup kayit sayisini dondurur
int bursOku(struct Ogrenci liste[], int kapasite) {
    FILE *dosya = fopen(BURS_DOSYA, "r");
    int sayac = 0;

    // Dosya acilamazsa hata verip -1 dondurur
    if (dosya == NULL) {
        printf("%s acilamadi.\n", BURS_DOSYA);
        return -1;
    }

    // Kapasite dolmayana ve her satirdan 2 alan okunabildikce diziye yazar
    while (sayac < kapasite &&
           fscanf(dosya, "%lld %lf", &liste[sayac].tc, &liste[sayac].miktar) == 2) {
        sayac++;
    }

    fclose(dosya);
    return sayac;
}

// verilen.txt dosyasini okuyup kayit sayisini dondurur
int verilenOku(struct Ogrenci liste[], int kapasite) {
    FILE *dosya = fopen(VERILEN_DOSYA, "r");
    int sayac = 0;

    if (dosya == NULL) {
        printf("%s acilamadi.\n", VERILEN_DOSYA);
        return -1;
    }

    while (sayac < kapasite &&
           fscanf(dosya, "%lld %lf", &liste[sayac].tc, &liste[sayac].miktar) == 2) {
        sayac++;
    }

    fclose(dosya);
    return sayac;
}

// Burs almayanlari bulup almayan.txt'ye yazar ve toplami *toplam uzerinden gunceller
int almayanlariYaz(const struct Ogrenci burs[], int bursSayisi,
                   const struct Ogrenci verilen[], int verilenSayisi,
                   double *toplam) {
    // Cikti dosyasini yazma modunda acar (yoksa olusturur,varsa uzerine yazar)
    FILE *dosya = fopen(ALMAYAN_DOSYA, "w");
    int i, j, bulundu;

    // Dosya olusturma/yazma hatasinda 0 dondurur
    if (dosya == NULL) {
        printf("%s olusturulamadi.\n", ALMAYAN_DOSYA);
        return 0;
    }

    // main'deki toplam degiskenini sifirlar
    *toplam = 0.0;

    for (i = 0; i < bursSayisi; i++) {
        bulundu = 0;
        for (j = 0; j < verilenSayisi; j++) {
            if (burs[i].tc == verilen[j].tc) {
                bulundu = 1;
                break;
            }
        }

        // bulundu 0 ise (!bulundu dogruysa) ogrenci bursu almamistir
        if (!bulundu) {
            fprintf(dosya, "%lld %.2f\n", burs[i].tc, burs[i].miktar);
            *toplam += burs[i].miktar;
        }
    }

    fprintf(dosya, "Toplam : %.2f TL\n", *toplam);
    fclose(dosya);
    return 1;
}

// Programin baslangic fonksiyonu
int main(void) {
    struct Ogrenci burs[MAX_KAYIT];
    struct Ogrenci verilen[MAX_KAYIT];
    int bursSayisi, verilenSayisi;
    double toplam = 0.0;

    // burs.txt okunur; hata varsa program sonlanir
    bursSayisi = bursOku(burs, MAX_KAYIT);
    if (bursSayisi < 0) {
        return 1;
    }

    // verilen.txt okunur; hata varsa program sonlanir
    verilenSayisi = verilenOku(verilen, MAX_KAYIT);
    if (verilenSayisi < 0) {
        return 1;
    }

    // Karsilastirma ve yazma yapilir; toplamin guncellenmesi icin &toplam verilir
    if (!almayanlariYaz(burs, bursSayisi, verilen, verilenSayisi, &toplam)) {
        return 1;
    }

    printf("Islem tamamlandi. Toplam odenmeyen burs: %.2f TL\n", toplam);
    return 0;
}