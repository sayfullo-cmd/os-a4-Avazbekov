#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core.h"

#define SLOT_COUNT 10
#define MAX_BOOKINGS 2
#define DISCOUNT 10
#define DATA_FILE "bookings.txt"

typedef struct {
    const char *name;
    int price;
    int subscription;
} Service;

typedef struct {
    const char *name;
    int extra;
} Car;

static const Service services[] = {
    {"Tashqi yuvish", 35000, 0},
    {"Komplekt yuvish", 60000, 0},
    {"Premium yuvish", 120000, 0},
    {"Oylik obuna", 200000, 1}
};

static const Car cars[] = {
    {"Sedan", 0},
    {"Krossover", 10000},
    {"Jip", 20000}
};

static int booked[SLOT_COUNT];
static const int slot_minutes[SLOT_COUNT] = {
    9 * 60, 10 * 60, 11 * 60, 12 * 60, 13 *  60,
    14 * 60, 15 * 60, 16 * 60, 17 * 60, 18 * 60
};

static void load_bookings(void)
{
    FILE *file = fopen(DATA_FILE, "r");
    int i, value;

    if (file == NULL)
        return;

    for (i = 0; i < SLOT_COUNT && fscanf(file, "%d", &value) == 1; i++) {
        if (value < 0)
            value = 0;
        if (value > MAX_BOOKINGS)
            value = MAX_BOOKINGS;
        booked[i] = value;
    }
    fclose(file);
}

static int save_bookings(void)
{
    FILE *file = fopen(DATA_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Xatolik: bookings.txt faylini yozish uchun ochib bo'lmadi.\n");
        return 0;
    }

    for (i = 0; i < SLOT_COUNT; i++)
        fprintf(file, "%d\n", booked[i]);

    if (fclose(file) != 0) {
        printf("Xatolik: faylni saqlash yakunlanmadi.\n");
        return 0;
    }
    return 1;
}

static void show_services(void)
{
    int i;
    printf("\n--- Xizmatlar ---\n");
    for (i = 0; i < 4; i++)
        printf("%d. %-18s %d so'm\n", i + 1, services[i].name, services[i].price);
}

static void show_slots(void)
{
    int i;
    printf("\n--- Vaqtlar jadvali ---\n");
    for (i = 0; i < SLOT_COUNT; i++) {
        printf("%02d:00 - %s (%d/%d buyurtma)\n",
               9 + i, booked[i] >= MAX_BOOKINGS ? "Band" : "Bo'sh",
               booked[i], MAX_BOOKINGS);
    }
}

static void calculate_price(void)
{
    int service_choice, car_choice, first_order;
    int price;

    show_services();
    printf("Xizmatni tanlang (1-4): ");
    if (scanf("%d", &service_choice) != 1 || service_choice < 1 || service_choice > 4) {
        printf("Noto'g'ri xizmat tanlandi.\n");
        return;
    }

    printf("\nAvtomobil turi:\n1. Sedan\n2. Krossover\n3. Jip\nTanlang (1-3): ");
    if (scanf("%d", &car_choice) != 1 || car_choice < 1 || car_choice > 3) {
        printf("Noto'g'ri avtomobil turi.\n");
        return;
    }

    printf("Birinchi buyurtmangizmi? (1-ha, 0-yo'q): ");
    if (scanf("%d", &first_order) != 1 || (first_order != 0 && first_order != 1)) {
        printf("Faqat 1 yoki 0 kiriting.\n");
        return;
    }

    price = calc_price(services[service_choice - 1].price,
                       cars[car_choice - 1].extra,
                       first_order,
                       services[service_choice - 1].subscription,
                       DISCOUNT);

    printf("\nYakuniy narx: %d so'm\n", price);
    if (first_order && !services[service_choice - 1].subscription)
        printf("Sizga %d%% chegirma qo'llandi.\n", DISCOUNT);
    else
        printf("Chegirma qo'llanmadi.\n");
}

static void make_booking(void)
{
    int now_hour, now_minute, now_total, available[SLOT_COUNT];
    int count, i, choice;

    printf("Hozirgi soatni kiriting (0-23): ");
    if (scanf("%d", &now_hour) != 1 || now_hour < 0 || now_hour > 23) {
        printf("Soat noto'g'ri kiritildi.\n");
        return;
    }
    printf("Hozirgi daqiqani kiriting (0-59): ");
    if (scanf("%d", &now_minute) != 1 || now_minute < 0 || now_minute > 59) {
        printf("Daqiqa noto'g'ri kiritildi.\n");
        return;
    }

    now_total = now_hour * 60 + now_minute;
    count = free_slots(booked, slot_minutes, SLOT_COUNT, MAX_BOOKINGS,
                       1, now_total, 60, available);

    if (count == 0) {
        printf("Hozircha buyurtma berish mumkin bo'lgan vaqt yo'q.\n");
        return;
    }

    printf("\nBo'sh vaqtlar (kamida 60 daqiqa oldin):\n");
    for (i = 0; i < count; i++)
        printf("%d. %02d:00\n", i + 1, 9 + available[i]);

    printf("Vaqtni tanlang: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > count) {
        printf("Noto'g'ri tanlov.\n");
        return;
    }

    booked[available[choice - 1]]++;
    if (save_bookings())
        printf("Buyurtma muvaffaqiyatli saqlandi: %02d:00.\n", 9 + available[choice - 1]);
}

int main(void)
{
    int choice;
    load_bookings();

    printf("====================================\n");
    printf("       AVTOWASH BOSHQARUV TIZIMI\n");
    printf("====================================\n");

    do {
        printf("\n1. Xizmatlar va narxlarni ko'rish\n");
        printf("2. Buyurtma narxini hisoblash\n");
        printf("3. Bo'sh vaqtlarni ko'rish\n");
        printf("4. Yangi buyurtma band qilish\n");
        printf("0. Chiqish\n");
        printf("Tanlovingiz: ");

        if (scanf("%d", &choice) != 1) {
            printf("Kiritish xatosi. Dastur yakunlanadi.\n");
            break;
        }

        switch (choice) {
            case 1: show_services(); break;
            case 2: calculate_price(); break;
            case 3: show_slots(); break;
            case 4: make_booking(); break;
            case 0: printf("Dasturdan foydalanilganingiz uchun rahmat!\n"); break;
            default: printf("Bunday menyu mavjud emas.\n");
        }
    } while (choice != 0);

    return 0;
}
