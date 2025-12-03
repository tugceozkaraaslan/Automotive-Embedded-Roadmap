#include <stdio.h>
#include <stdint.h>
#include <unistd.h> // Linux/Mac için uyku fonksiyonu. Windows için: <windows.h>

// --- DONANIM TANIMLARI ---
// Sanal Register (8 bit): [0 0 0 0 0 Yeşil Sarı Kırmızı]
uint8_t LIGHT_REG = 0; 

// Interrupt Bayrağı (Donanım değiştireceği için volatile!)
volatile int pedestrian_button_pressed = 0;

// --- GÖREV TAMAMLANDI: BITWISE MAKROLARI ---
// Bu satırlar Register Manipülasyonu dersimizin özeti:

// Düzeltilmiş Makrolar (1 yerine 1U kullanıyoruz)

// Kırmızı (Bit 0)
#define RED_ON      (LIGHT_REG |= (1U << 0))
#define RED_OFF     (LIGHT_REG &= ~(1U << 0))

// Sarı (Bit 1)
#define YELLOW_ON   (LIGHT_REG |= (1U << 1))
#define YELLOW_OFF  (LIGHT_REG &= ~(1U << 1))

// Yeşil (Bit 2)
#define GREEN_ON    (LIGHT_REG |= (1U << 2))
#define GREEN_OFF   (LIGHT_REG &= ~(1U << 2))

// Yardımcı Fonksiyon: Şu an hangi ışıkların yandığını ekrana basar
void print_lights() {
    printf("Register: 0x%02X -> [ ", LIGHT_REG);
    if(LIGHT_REG & (1<<0)) printf("KIRMIZI ");
    if(LIGHT_REG & (1<<1)) printf("SARI ");
    if(LIGHT_REG & (1<<2)) printf("YESIL ");
    printf("]\n");
}

// --- INTERRUPT SERVICE ROUTINE (ISR) ---
// Bu fonksiyonu biz çağırmıyoruz, donanım (simülasyon) çağırıyor.
void EXTI_IRQHandler() {
    printf("\n!!! KESME: Yaya Butonuna Basildi! (ISR Calisti) !!!\n");
    // KURAL: ISR içinde sadece bayrağı kaldır ve kaç.
    pedestrian_button_pressed = 1;
}

// --- ANA DÖNGÜ ---
void traffic_light_loop() {
    int time_counter = 0;
    int state = 0; // 0:Kırmızı, 1:Kırmızı+Sarı, 2:Yeşil, 3:Sarı

    while(1) {
        // 1. GÜVENLİK KONTROLÜ (Interrupt Geldi mi?)
        // Şoför yeşilde geçiyor olsa bile yaya bastıysa hemen Kırmızıya dönmeliyiz.
        if (pedestrian_button_pressed) {
            printf(">> GUVENLI MOD AKTIF: Yayaya Yol Veriliyor...\n");
            
            // Tüm ışıkları söndür, sadece Kırmızıyı yak
            GREEN_OFF; YELLOW_OFF; RED_ON;
            
            print_lights();
            sleep(3); // Yayaya 3 saniye ver
            
            // Bayrağı temizle (Reset) ki sistem normale dönsün
            pedestrian_button_pressed = 0;
            printf(">> Guvenli Mod Bitti. Normale donuluyor.\n");
            state = 0; // Başa (Kırmızıya) sar
        }

        // 2. NORMAL AKIŞ (State Machine)
        switch(state) {
            case 0: // Sadece KIRMIZI
                RED_ON; YELLOW_OFF; GREEN_OFF;
                break;
            case 1: // KIRMIZI + SARI (Hazırlan)
                RED_ON; YELLOW_ON; GREEN_OFF;
                break;
            case 2: // YESIL (Geç)
                RED_OFF; YELLOW_OFF; GREEN_ON;
                break;
            case 3: // SARI (Durmaya Hazırlan)
                RED_OFF; YELLOW_ON; GREEN_OFF;
                break;
        }

        print_lights();
        
        // Durum geçişi
        state++;
        if(state > 3) state = 0;

        // 3. SİMÜLASYON (Donanım Taklidi)
        // Her tur 1 saniye bekliyoruz.
        sleep(1);
        time_counter++;

        // Senaryo: Sistem açıldıktan 5 saniye sonra biri butona basmış gibi yapalım.
        if (time_counter == 5) {
            time_counter = 0; // Sayaç sıfırla
            EXTI_IRQHandler(); // Sanal olarak düğmeye basıyoruz
        }
    }
}

int main() {
    printf("--- Trafik Isigi Kontrolcusu Baslatiliyor ---\n");
    traffic_light_loop();
    return 0;
}