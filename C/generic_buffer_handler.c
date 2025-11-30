#include <stdio.h>
#include <stdlib.h> // malloc ve NULL için

// --- stdint.h YERİNE MANUEL TANIMLAR ---
// Derleyicinin "unsigned char"ı 1 byte, "int"i 4 byte kabul ettiğini varsayıyoruz (32-bit sistem).
typedef unsigned char   uint8_t;  // 1 Byte, İşaretsiz (0..255)
typedef unsigned short  uint16_t; // 2 Byte, İşaretsiz
typedef unsigned int    uint32_t; // 4 Byte, İşaretsiz

// --- YAPILAR ---

struct BufferHandler {
    void* buffer_ptr; 
    int total_capacity; 
};

// Callback tipi
typedef void (*CopyCompleteCallback)(int bytes_copied);

// --- FONKSİYONLAR ---

void copy_to_buffer(struct BufferHandler* handler, void* data, int data_size, CopyCompleteCallback on_complete) {
    
    // 1. Güvenlik Kontrolü
    if (data_size > handler->total_capacity) {
        data_size = handler->total_capacity; 
    }

    // 2. Casting (Tür Dönüşümü)
    // uint8_t kullanarak 1 baytlık adımlarla işlem yapacağımızı garanti ediyoruz.
    uint8_t* dest = (uint8_t*) handler->buffer_ptr; 
    uint8_t* src = (uint8_t*) data;

    // 3. Kopyalama (Ve XOR Görevi Buraya Gelecek)
    for(int i = 0; i < data_size; i++) {
        dest[i] = src[i]; 
    }

    // 4. Callback Çağrısı
    if (on_complete != NULL) {
        on_complete(data_size); 
    }
}

// --- TEST KODU (MAIN) ---

void my_process_finished(int bytes) {
    printf(">> CALLBACK: %d byte kopyalandi!\n", bytes);
}

int main() {
    // 1. Bellek alanı (Buffer)
    char my_memory[100]; 
    
    // 2. Handler ayarı
    struct BufferHandler myHandler;
    myHandler.buffer_ptr = my_memory; 
    myHandler.total_capacity = 100;

    // 3. Veri
    // uint16_t dizisi (2 byte'lık veriler)
    uint16_t sensor_data[] = {0xAABB, 0xCCDD, 0xEEFF}; 

    // 4. Çalıştır
    // sizeof(sensor_data) toplam byte sayısını verir (3 eleman * 2 byte = 6 byte)
    copy_to_buffer(&myHandler, sensor_data, sizeof(sensor_data), my_process_finished);

    // Sonucu kontrol edelim (İlk byte ne oldu?)
    // Little Endian sistemde 0xAABB -> Bellekte BB AA diye durur.
    // İlk byte 0xBB (187 decimal) olmalı.
    unsigned char* sonuc = (unsigned char*)my_memory;
    printf("Bellekteki ilk byte: 0x%X\n", sonuc[0]);

    return 0;
}