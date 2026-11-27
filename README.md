# AvtoWash — C tilida buyurtma va vaqtlarni boshqarish tizimi

**Talaba:** Sayfullo Avazbekov  
**Guruh:** SRM003-2  
**Fan:** Operatsion tizimlar  
**Topshiriq:** 4-topshiriq (mustaqil mavzu)

## Loyiha haqida

AvtoWash — avtomobil yuvish xizmatlari narxini hisoblash va buyurtma vaqtlarini boshqarish uchun C tilida yozilgan konsol dasturi. Dastur xizmat turini va avtomobil turini tanlash, birinchi buyurtma uchun chegirma hisoblash, bo'sh vaqtlarni aniqlash hamda yangi buyurtmani faylda saqlash imkonini beradi.

## Asosiy imkoniyatlar

- Xizmatlar va ularning narxlarini ko'rish.
- Avtomobil turiga qarab qo'shimcha narxni hisoblash.
- Birinchi buyurtmaga 10% chegirma qo'llash (oylik obunaga chegirma berilmaydi).
- Har bir vaqt oralig'iga ko'pi bilan 2 ta buyurtma qabul qilish.
- Bugungi kun uchun o'tib ketgan yoki kamida 60 daqiqa qolmagan vaqtlarni yashirish.
- Buyurtmalar sonini `bookings.txt` faylida saqlash va dastur qayta ishga tushganda o'qish.

## Fayllar tuzilishi

- `main.c` — menyu, foydalanuvchi bilan ishlash va faylga murojaat qilish.
- `core.c` — narx hisoblash va bo'sh vaqtlarni aniqlash algoritmlari.
- `core.h` — funksiyalar e'lonlari.
- `Makefile` — dasturni kompilyatsiya qilish va ishga tushirish buyruqlari.
- `bookings.txt` — dastur birinchi buyurtmani saqlaganda avtomatik yaratiladi.

## Talablar

- GCC kompilyatori.
- Linux, macOS yoki Windows (MinGW-w64/MSYS2 orqali GCC).

## Kompilyatsiya va ishga tushirish

Linux/macOS yoki GCC o'rnatilgan terminalda:

```bash
make
make run
```

Yoki Makefile ishlatmasdan:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c core.c -o avtowash
./avtowash
```

Windows terminalida kompilyatsiya:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c core.c -o avtowash.exe
avtowash.exe
```

## Operatsion tizimlar fani bilan bog'liqligi

Dastur operatsion tizim taqdim etadigan fayl bilan ishlash imkoniyatlaridan foydalanadi: `fopen()` orqali fayl ochiladi, `fscanf()` orqali ma'lumot o'qiladi, `fprintf()` orqali yoziladi va `fclose()` orqali fayl yopiladi. Shu orqali buyurtmalar dastur yakunlangandan keyin ham saqlanib qoladi. Dastur GCC yordamida alohida bajariluvchi faylga kompilyatsiya qilinadi.

## Algoritmlar

1. **Narx hisoblash:** asosiy narx va avtomobil qo'shimchasi yig'iladi; shart bajarilsa chegirma hisoblanadi. Vaqt murakkabligi — `O(1)`.
2. **Bo'sh vaqtlarni aniqlash:** barcha vaqt oralig'i bir marta tekshiriladi; band yoki juda yaqin vaqtlar o'tkazib yuboriladi. Vaqt murakkabligi — `O(n)`.
3. **Fayl bilan ishlash:** buyurtmalar soni dasturdan chiqishda emas, har bir yangi buyurtmadan keyin faylga yoziladi; qayta ishga tushganda fayldan tiklanadi.

## Muallif

Sayfullo Avazbekov — SRM003-2
