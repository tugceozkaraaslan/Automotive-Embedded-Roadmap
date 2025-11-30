#include <stdio.h>
#include <stdint.h>
#include <string.h>

// HEDEF: Bu ham veriyi aşağıdaki struct'a dönüştürmek
// Gelen veri formatı (Toplam 6 byte):
// [Header 1 byte] [RPM 2 byte] [Speed 1 byte] [Temperature 1 byte] [Status 1 byte]
// Status byte detayı: 0. bit -> Motor Çalışıyor mu?, 1. bit -> Arıza Lambası Yanıyor mu?

typedef struct {
    uint8_t header;      // 0xAA olmalı
    uint16_t rpm;        // Motor Devri
    uint8_t speed;       // Hız
    uint8_t temperature; // Sıcaklık
    uint8_t status;      // Durum bitleri
}  __attribute__((packed))VehicleData;  // Padding'i önlemek için packed attribute kullanıyoruz

void parse_vehicle_data(void *ptr) {
    // GÖREV 1: void pointer'ı uygun bir formata cast et
    // İPUCU: (uint8_t*) kullanarak byte byte erişebilirsin.
    
    uint8_t *bytePtr = (uint8_t*)ptr;


    // GÖREV 2: Verileri struct içine doldur.
    // DİKKAT: RPM 2 byte olduğu için (High Byte + Low Byte) birleştirmen gerekebilir.
    
    // Örn: Veri Big Endian geliyorsa? (Burada Little Endian varsayalım, direkt atama yap)
    
    VehicleData car;
    car.header = bytePtr[0];
    car.rpm = bytePtr[1] | (bytePtr[2] << 8); // Little Endian için
    car.speed = bytePtr[3];
    car.temperature = bytePtr[4];
    car.status = bytePtr[5];

    // ... struct doldurma kodları buraya ... 
    // memcpy kullanabilirsin AMA pointer aritmetiği ile manuel yapmanı istiyorum.
    
    // GÖREV 3: Status byte içindeki 2. biti (Arıza Işığı) kontrol et.
    // Bitwise AND (&) kullan.
    int ariza_var_mi = 0; // KOD BURAYA
    // Kopyanın kralı:
    if (car.status & (1 << 1)) { 
        ariza_var_mi = 1;
    }
    else {
        ariza_var_mi = 0;
    }
    
    
    printf("--- Arac Verileri ---\n");
    printf("RPM: %d\n", car.rpm);
    printf("Hiz: %d km/h\n", car.speed);
    printf("Sicaklik: %d C\n", car.temperature);
    
    if(ariza_var_mi) {
        printf("UYARI: Motor Ariza Isigi YANIYOR!\n");
    } else {
        printf("Durum: Normal\n");
    }
}

int main() {
    // Simüle edilmiş CAN verisi (Raw Bytes)
    // 0xAA -> Header
    // 0x0B 0xB8 -> 3000 RPM (Hex karşılığı)
    // 0x64 -> 100 km/h
    // 0x5A -> 90 Derece
    // 0x02 -> Status (0000 0010) -> 1. bit (arıza) aktif.
    
    uint8_t raw_data[] = {0xAA, 0xB8, 0x0B, 0x64, 0x5A, 0x02}; 
    // Not: RPM için 0xB8 0x0B yazdım (Little Endian: 0x0BB8 = 3000)

    parse_vehicle_data(raw_data);
    printf("\n--- GOREV 2: Padding Testi ---\n");
    
    // Tembel Yöntem: Direkt Cast Etmek
    // (void pointer'ı direkt struct pointer'ına çeviriyoruz)
    VehicleData *tembel_car = (VehicleData*)raw_data;

    printf("Tembel Yontem RPM: %d (Beklenen: 3000)\n", tembel_car->rpm);
    printf("Tembel Yontem Hiz: %d (Beklenen: 100)\n", tembel_car->speed);
    
    // Bellekte Struct'ın kapladığı yere bak
    printf("Struct Boyutu (sizeof): %lu byte (Beklenen: 6 byte)\n", sizeof(VehicleData));
    return 0;
}