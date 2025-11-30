#include <stdio.h>
#include <stdint.h>// Normal Yapı


// Bellek Hizalaması nedeniyle araya boşluklar (padding) eklenir.
// Bu nedenle yapı boyutu beklenenden daha büyük olabilir. 4 byte -1 byte - 1 byte = 6 byte beklenirken, hizalama nedeniyle 8 byte olabilir.

struct Araba {
    uint32_t kilometre;   // 4 Byte
    uint8_t  kapi_sayisi; // 1 Byte
    uint8_t  vites;       // 1 Byte
    
};

// Sıkıştırılmış (Packed) Yapı
// Not: __attribute__((packed)) GCC derleyicisi içindir.
struct __attribute__((packed)) ArabaSikistirilmis {
    uint8_t  kapi_sayisi; // 1 Byte 
    uint32_t kilometre;   // 4 Byte
    uint8_t  vites;       // 1 Byte
};

int main()
{
    printf("Normal Yapi Boyutu: %zu bytes\n", sizeof(struct Araba));
    printf("preslenmis Yapi Boyutu: %zu bytes\n", sizeof(struct ArabaSikistirilmis));
    return 0;

}