#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "oyunlar.h"

// Yard�mc� Fonksiyon: Asal m� de�il mi?
int asalKontrol(int n) {
    if (n < 2) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// MOD 1: Yak�n-Uzak ve Asal �pucu
// MOD 1: Yakin-Uzak ve Asal Ipucu
void modYakinUzak(int zorluk) {
    int maxSayi = (zorluk == 1) ? 100 : 1000;
    int hedef = rand() % maxSayi + 1;
    int tahmin, deneme = 0;

    printf("\n--- MOD 1: Yakin-Uzak Basladi (%d araliginda) ---\n", maxSayi);
    
    if (asalKontrol(hedef)) {
        printf("SINYAL: Su anda gizemli bir ASAL sayi ariyorsun!\n");
    } else {
        printf("SINYAL: Aradigin sayi asal degil.\n");
    }

    do {
        printf("Tahminin: ");
        scanf("%d", &tahmin);
        deneme++;

        int fark = abs(hedef - tahmin);
        int carpan = (zorluk== 1) ? 1 : 10;

        if (fark == 0) {
            printf("\nTEBRIKLER! %d denemede buldun.\n", deneme);
        } else if (fark <= 20 * carpan ) {
            printf("ELIN YANIYOR! (Cok cok yakin)\n");
        } else if (fark <= 100 * carpan ) {
            printf("Sicak! (Yaklasiyorsun)\n");
        } else if (fark <= 250 * carpan ) {
            printf("Ilik... (Biraz daha gayret)\n");
        } else {
            printf("Buz gibi! (Cok uzaktasin)\n");
        }

        if (tahmin < hedef) printf("Ipucu: Daha buyuk bir sayi dene.\n");
        else if (tahmin > hedef) printf("Ipucu: Daha kucuk bir sayi dene.\n");

    } while (tahmin != hedef); 

    // Dongu bitti, simdi skoru kaydediyoruz:
    skorKaydet("Yakin-Uzak", deneme); 
}
// MOD 2: Klasik Alt-Ust
void modKlasik(int zorluk) {
    int maxSayi = (zorluk == 1) ? 100 : 1000;
    int hedef = rand() % maxSayi + 1;
    int tahmin, deneme = 0;

    printf("\n--- MOD 2: Klasik Alt-Ust (%d araliginda) ---\n", maxSayi);

    do {
        printf("Tahmin: ");
        scanf("%d", &tahmin);
        deneme++;

        if (tahmin > hedef) printf("Daha KUCUK bir sayi!\n");
        else if (tahmin < hedef) printf("Daha BUYUK bir sayi!\n");
        else printf("\nTEBRIKLER! %d denemede buldun.\n", deneme);

    } while (tahmin != hedef);
}

// MOD 3: Sayi Analizi (Benzersiz Rakamlar)
void modAnaliz(int basamak) {
    int hedef[5], tahmin[5], tahminSayi;
    int dogruYer, yanlisYer;
    int denemeSayisi = 0;

    for (int i = 0; i < basamak; i++) {
        int yeniRakam, benzersizMi;
        do {
            benzersizMi = 1;
            yeniRakam = rand() % 10;
            if (i == 0 && yeniRakam == 0) benzersizMi = 0; 
            for (int j = 0; j < i; j++) {
                if (hedef[j] == yeniRakam) {
                    benzersizMi = 0;
                    break;
                }
            }
        } while (!benzersizMi);
        hedef[i] = yeniRakam;
    }

    printf("\n--- MOD 3: %d Basamakli Sayi Analizi ---\n", basamak);
    printf("Ipucu: + (Dogru yer), - (Yanlis yer)\n");

    while (1) {
          denemeSayisi++;
        dogruYer = 0; yanlisYer = 0;
        printf("\nTahminini gir: ");
        scanf("%d", &tahminSayi);

        int temp = tahminSayi;
        for (int i = basamak - 1; i >= 0; i--) {
            tahmin[i] = temp % 10;
            temp /= 10;
        }

        for (int i = 0; i < basamak; i++) {
            for (int j = 0; j < basamak; j++) {
                if (tahmin[i] == hedef[j]) {
                    if (i == j) dogruYer++;
                    else yanlisYer++;
                }
            }
        }

        if (dogruYer == basamak) {
            printf("BINGO! Sayiyi buldun: +%d\n", dogruYer);
            skorKaydet("Sayi  Analizi", denemeSayisi);
            break;
        } else {
            printf("Sonuc: +%d | -%d\n", dogruYer, yanlisYer);
        }
    }
}
void skorKaydet(char* modIsmi, int deneme) {
    FILE *dosya = fopen("scores.txt", "a"); // "a" modu dosyan�n sonuna ekleme yapar
    if (dosya == NULL) {
        printf("\nHATA: Skor dosyasi bulunamadi!\n");
        return;
    }
    fprintf(dosya, "Mod: %-15s | Skor: %d Deneme\n", modIsmi, deneme);
    fclose(dosya);
    printf("\n>>> Skorunuz basariyla kaydedildi!\n");
}
