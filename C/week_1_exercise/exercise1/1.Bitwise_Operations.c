#include <stdio.h>
#include <stdint.h>

// BIT MASKELERİ (Hangi bitin ne işe yaradığı)
#define FARLAR_ACIK     0x01  // 0000 0001 (1. bit)
#define SINYAL_SAG      0x02  // 0000 0010 (2. bit)
#define SINYAL_SOL      0x04  // 0000 0100 (3. bit)
#define MOTOR_CALISIYOR 0x80  // 1000 0000 (8. bit)

int main() {
    // Başlangıçta her şey kapalı (0000 0000) 
    uint8_t arac_durumu = 0; 

    // GÖREV 1: Motoru çalıştır (8. biti 1 yap)
    // İpucu: Bitwise OR (|) operatörü kullanmalısın.
    arac_durumu = arac_durumu | (1<<7);

    // GÖREV 2: Farları aç (1. biti 1 yap)
    // Mevcut duruma ekleme yapmalısın.
    arac_durumu = arac_durumu | (1<<0);
    // Kontrol: Bakalım ne olmuş? (Hexadecimal basar)
    printf("Arac Durumu (Hex): 0x%X\n", arac_durumu);

    return 0;
}