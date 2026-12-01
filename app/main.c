#include <stdint.h>

uint32_t test_data = 0x12345678;   /* .data – צריך להיות 0x12345678 ב-main */
uint32_t test_bss;                 /* .bss  – צריך להיות 0 ב-main */

int main(void)
{
    test_bss = test_data;
    while (1) {
    }
}