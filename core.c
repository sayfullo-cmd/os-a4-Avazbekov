#include "core.h"

int calc_price(int base_price, int car_extra, int is_first_order,
               int is_subscription, int discount_percent)
{
    long price = (long)base_price + (long)car_extra;

    if (price < 0)
        price = 0;
    if (discount_percent < 0)
        discount_percent = 0;
    if (discount_percent > 100)
        discount_percent = 100;

    if (is_first_order && !is_subscription && discount_percent > 0)
        price = (price * (100 - discount_percent) + 50) / 100;

    return (int)price;
}

int free_slots(const int *booked, const int *slot_minutes, int n,
               int max_per_slot, int is_today, int now_minutes,
               int lead_minutes, int *out_idx)
{
    int count = 0;
    int i;

    if (booked == 0 || slot_minutes == 0 || out_idx == 0 || n <= 0 || max_per_slot <= 0)
        return 0;

    for (i = 0; i < n; i++) {
        if (is_today && slot_minutes[i] < now_minutes + lead_minutes)
            continue;
        if (booked[i] >= max_per_slot)
            continue;
        out_idx[count++] = i;
    }

    return count;
}
