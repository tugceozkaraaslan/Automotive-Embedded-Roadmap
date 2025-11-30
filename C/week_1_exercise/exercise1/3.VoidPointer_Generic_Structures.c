#include <stdio.h>
#include <stdint.h>

struct __attribute__((packed)) ArabaSikistirilmis {
    uint8_t  kapi_sayisi; // 1 Byte 
    uint32_t kilometre;   // 4 Byte
    uint8_t  vites;       // 1 Byte
};


void bakim_yap(void* veri_ptr) {
    // GÖREV: void pointer'ı, Araba struct pointer'ına çevir (Cast et).
    struct Araba* benim_arabam = (struct Araba*) veri_ptr;s

    // Şimdi verilere erişebiliriz
    benim_arabam->kilometre += 1000;
    
    printf("Bakim yapildi! Yeni KM: %d\n", benim_arabam->kilometre);
}
int main()
{
    struct Araba  Mercedes;
    Mercedes.kapi_sayisi = 4;
    Mercedes.kilometre = 50000;
    Mercedes.vites = 1;

    bakim_yap(&Mercedes);
    
}