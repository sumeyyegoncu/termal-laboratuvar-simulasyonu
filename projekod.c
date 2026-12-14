
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 8
#define C_SU 4186.0

char muhendis[100];
char sicil[50];

const char *malzemeler[N] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};

double c[N] = {
    900, 385, 450, 235, 129, 128, 523, 840
};

double rho[N] = {
    2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500
};

double alpha[N] = {
    23e-6, 17e-6, 12e-6, 19e-6,
    14e-6, 29e-6, 8.6e-6, 9e-6
};

double k[N] = {
    237, 401, 80, 429, 318, 35, 22, 1.0
};

/* Negatif fiziksel buyuklukleri pozitife cevirir. */
void pozitifYap(double *deger) {
    *deger = (*deger < 0) ? -*deger : *deger;
}

/* En buyuk ve en kucuk sonucu bulur. */
void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;

    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;

        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }
}

/* Ortak deney tutanagi yazdirma fonksiyonu. */
void sonuclariYaz(const double *sonuclar,
                  const char *baslik,
                  const char *birim) {
    int maxIndis, minIndis;

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s", muhendis);
    printf("Sicil No : %s", sicil);
    printf("%s\n", baslik);
    printf("------------------------------------\n");

    for (int i = 0; i < N; i++) {
        printf("%-12s : %.2f %s\n",
               *(malzemeler + i),
               *(sonuclar + i),
               birim);
    }

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis), birim);

    printf("En dusuk  : %s (%.2f %s)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis), birim);
}

/* 1. ISI MIKTARI */
void isiMiktari(const double *m, const double *dT) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);
    }

    sonuclariYaz(sonuclar, "Deney 1: Isi Miktari", "J");

    if (*dT < 0)
        printf("Yorum: Cisim isi verdi.\n");
    else
        printf("Yorum: Cisim isi aldi.\n");

    free(sonuclar);
}

/* 2. SICAKLIK DEGISIMI */
void sicaklikDegisimi(const double *Q, const double *m) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
    }

    sonuclariYaz(sonuclar, "Deney 2: Sicaklik Degisimi", "C");

    free(sonuclar);
}

/* 3. KUTLE OLCUMU */
void kutleOlcumu(const double *V) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = (*(rho + i)) * (*V);
    }

    sonuclariYaz(sonuclar, "Deney 3: Kutle Olcumu", "kg");

    free(sonuclar);
}

/* 4. ISI SIGASI */
void isiSigasi(const double *V) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        double kutle = (*(rho + i)) * (*V);
        *(sonuclar + i) = kutle * (*(c + i));
    }

    sonuclariYaz(sonuclar, "Deney 4: Isi Sigasi", "J/K");

    free(sonuclar);
}

/* 5. BOYCA UZAMA */
void boycaUzama(const double *L0, const double *dT) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) =
            (*L0) * (*(alpha + i)) * (*dT) * 1000.0;
    }

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s", muhendis);
    printf("Sicil No : %s", sicil);
    printf("Deney 5: Boyca Uzama\n");
    printf("------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double sonBoy = (*L0) +
                        ((*(sonuclar + i)) / 1000.0);

        printf("%-12s : Uzama = %.2f mm, Son boy = %.6f m\n",
               *(malzemeler + i),
               *(sonuclar + i), sonBoy);
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek uzama: %s (%.2f mm)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En dusuk uzama: %s (%.2f mm)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    free(sonuclar);
}

/* 6. HACIMCE GENLESME */
void hacimceGenlesme(const double *V0, const double *dT) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) =
            (*V0) * (3.0 * (*(alpha + i))) * (*dT)
            * 1000000.0;
    }

    sonuclariYaz(sonuclar, "Deney 6: Hacimce Genlesme", "cm3");

    free(sonuclar);
}

/* 7. ISI ILETIMI */
void isiIletimi(const double *A, const double *d,
                const double *T1, const double *T2) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) =
            (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);
    }

    sonuclariYaz(sonuclar, "Deney 7: Isi Iletimi", "W");

    free(sonuclar);
}

/* 8. ISITICI SURESI */
void isiticiSuresi(const double *m, const double *dT,
                   const double *P) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) =
            (*m) * (*(c + i)) * (*dT) / (*P);
    }

    sonuclariYaz(sonuclar, "Deney 8: Isitici Suresi", "s");

    printf("\nDakika : Saniye bilgileri:\n");

    for (int i = 0; i < N; i++) {
        int toplamSaniye = (int)(*(sonuclar + i));
        int dakika = toplamSaniye / 60;
        int saniye = toplamSaniye % 60;

        printf("%-12s : %d dakika %d saniye\n",
               *(malzemeler + i), dakika, saniye);
    }

    free(sonuclar);
}

/* 9. ISIL DENGE */
void isilDenge(const double *m1, const double *T1,
               const double *m2, const double *T2) {
    double *sonuclar = malloc(N * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        double pay =
            (*m1) * (*(c + i)) * (*T1)
            + (*m2) * C_SU * (*T2);

        double payda =
            (*m1) * (*(c + i)) + (*m2) * C_SU;

        *(sonuclar + i) = pay / payda;
    }

    sonuclariYaz(sonuclar, "Deney 9: Isil Denge", "C");

    if (*T1 > *T2)
        printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
    else if (*T1 < *T2)
        printf("Yorum: Malzeme isi aldi, su isi verdi.\n");
    else
        printf("Yorum: Isi alisverisi olmadi.\n");

    free(sonuclar);
}

/* ANA PROGRAM */
int main() {
    int secim;
    int deneySayisi = 0;

    printf("Muhendis adini giriniz: ");
    fgets(muhendis, sizeof(muhendis), stdin);

    printf("Laboratuvar sicil numarasini giriniz: ");
    fgets(sicil, sizeof(sicil), stdin);

    /* fgets ile gelen satir sonlarini temizle. */
    muhendis[strcspn(muhendis, "\n")] = '\0';
    sicil[strcspn(sicil, "\n")] = '\0';

    do {
        printf("\n========== DENEY MENUSU ==========\n");
        printf("1 - Isi Miktari\n");
        printf("2 - Sicaklik Degisimi\n");
        printf("3 - Kutle Olcumu\n");
        printf("4 - Isi Sigasi\n");
        printf("5 - Boyca Uzama\n");
        printf("6 - Hacimce Genlesme\n");
        printf("7 - Isi Iletimi\n");
        printf("8 - Isitici Suresi\n");
        printf("9 - Isil Denge\n");
        printf("0 - Cikis\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Hatali giris! Program sonlandiriliyor.\n");
            break;
        }

        double m, dT, Q, V, L0, V0;
        double A, d, T1, T2, P, m1, m2;

        switch (secim) {

            case 1:
                printf("Kutle (kg): ");
                scanf("%lf", &m);
                pozitifYap(&m);

                printf("Sicaklik degisimi (C): ");
                scanf("%lf", &dT);

                isiMiktari(&m, &dT);
                deneySayisi++;
                break;

            case 2:
                printf("Isi miktari (J): ");
                scanf("%lf", &Q);

                do {
                    printf("Kutle (kg): ");
                    scanf("%lf", &m);
                    pozitifYap(&m);

                    if (m == 0)
                        printf("Kutle sifir olamaz!\n");
                } while (m == 0);

                sicaklikDegisimi(&Q, &m);
                deneySayisi++;
                break;

            case 3:
                printf("Hacim (m3): ");
                scanf("%lf", &V);
                pozitifYap(&V);

                kutleOlcumu(&V);
                deneySayisi++;
                break;

            case 4:
                printf("Hacim (m3): ");
                scanf("%lf", &V);
                pozitifYap(&V);

                isiSigasi(&V);
                deneySayisi++;
                break;

            case 5:
                printf("Ilk uzunluk (m): ");
                scanf("%lf", &L0);
                pozitifYap(&L0);

                printf("Sicaklik degisimi (C): ");
                scanf("%lf", &dT);

                boycaUzama(&L0, &dT);
                deneySayisi++;
                break;

            case 6:
                printf("Ilk hacim (m3): ");
                scanf("%lf", &V0);
                pozitifYap(&V0);

                printf("Sicaklik degisimi (C): ");
                scanf("%lf", &dT);

                hacimceGenlesme(&V0, &dT);
                deneySayisi++;
                break;

            case 7:
                printf("Alan (m2): ");
                scanf("%lf", &A);
                pozitifYap(&A);

                do {
                    printf("Kalınlik (m): ");
                    scanf("%lf", &d);
                    pozitifYap(&d);

                    if (d == 0)
                        printf("Kalınlik sifir olamaz!\n");
                } while (d == 0);

                printf("Sicak tarafin sicakligi (C): ");
                scanf("%lf", &T1);

                printf("Soguk tarafin sicakligi (C): ");
                scanf("%lf", &T2);

                isiIletimi(&A, &d, &T1, &T2);
                deneySayisi++;
                break;

            case 8:
                printf("Kutle (kg): ");
                scanf("%lf", &m);
                pozitifYap(&m);

                do {
                    printf("Sicaklik artisi (C): ");
                    scanf("%lf", &dT);

                    if (dT < 0)
                        printf("Sicaklik artisi negatif olamaz!\n");
                } while (dT < 0);

                do {
                    printf("Isitici gucu (W): ");
                    scanf("%lf", &P);
                    pozitifYap(&P);

                    if (P == 0)
                        printf("Guc sifir olamaz!\n");
                } while (P == 0);

                isiticiSuresi(&m, &dT, &P);
                deneySayisi++;
                break;

            case 9:
                printf("Malzemenin kutlesi (kg): ");
                scanf("%lf", &m1);
                pozitifYap(&m1);

                printf("Malzemenin sicakligi (C): ");
                scanf("%lf", &T1);

                printf("Suyun kutlesi (kg): ");
                scanf("%lf", &m2);
                pozitifYap(&m2);

                printf("Suyun sicakligi (C): ");
                scanf("%lf", &T2);

                while (m1 == 0 && m2 == 0) {
                    printf("Iki kutle ayni anda sifir olamaz!\n");

                    printf("Malzemenin kutlesi (kg): ");
                    scanf("%lf", &m1);
                    pozitifYap(&m1);

                    printf("Suyun kutlesi (kg): ");
                    scanf("%lf", &m2);
                    pozitifYap(&m2);
                }

                isilDenge(&m1, &T1, &m2, &T2);
                deneySayisi++;
                break;

            case 0:
                printf("\nProgram sonlandiriliyor.\n");
                printf("Bu oturumda yapilan deney sayisi: %d\n",
                       deneySayisi);
                break;

            default:
                printf("Gecersiz secim! 0-9 arasinda secim yapiniz.\n");
        }

    } while (secim != 0);

    return 0;
}
