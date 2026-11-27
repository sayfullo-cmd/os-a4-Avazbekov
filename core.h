#ifndef CORE_H
#define CORE_H

int calc_price(int base_price, int car_extra, int is_first_order,
               int is_subscription, int discount_percent);

int free_slots(const int *booked, const int *slot_minutes, int n,
               int max_per_slot, int is_today, int now_minutes,
               int lead_minutes, int *out_idx);

#endif
