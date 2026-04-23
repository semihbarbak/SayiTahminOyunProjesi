#ifndef OYUNLAR_H
#define OYUNLAR_H

// Mod 1: Yakin/Uzak ve Asal kontrolü
void modYakinUzak(int zorluk);

// Mod 2: Klasik Alt/Üst
void modKlasik(int zorluk);

// Mod 3: Sayi Analizi
void modAnaliz(int basamak);

// Yardýmcý fonksiyonlar
int asalKontrol(int n);
void skorKaydet(char* modIsmi, int deneme);

#endif
