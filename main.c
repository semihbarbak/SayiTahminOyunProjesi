#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "oyunlar.h" 

int main() {
    setlocale(LC_ALL, "Turkish");
    srand(time(NULL));

    int secim, zorluk;

    do {
        printf("\n========= SAYI TAHMIN OYUNU =========");
        printf("\n1. Mod: Yakin-Uzak");
        printf("\n2. Mod: Klasik Alt-Ust");
        printf("\n3. Mod: Sayi Analizi");
        printf("\n0. Cikis");
        printf("\nSeciminiz: ");
        scanf("%d", &secim);

        switch(secim) {
            case 1:
                printf("Zorluk (1: 1-100, 2: 1-1000): ");
                scanf("%d", &zorluk);
                modYakinUzak(zorluk);
                break;
            case 2:
                printf("Zorluk (1: 1-100, 2: 1-1000): ");
                scanf("%d", &zorluk);
                modKlasik(zorluk);
                break;
            case 3:
                printf("Basamak Sayisi (4 veya 5): ");
                scanf("%d", &zorluk);
                modAnaliz(zorluk);
                break;
            case 0:
                printf("Gorusmek uzere!\n");
                break;
            default:
                printf("Gecersiz secim!\n");
        }
    } while (secim != 0);

    return 0;
}
