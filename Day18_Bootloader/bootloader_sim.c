#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define FLASH_SIZE          0x2000      
#define BOOTLOADER_SIZE     0x0800     
#define APP_START            BOOTLOADER_SIZE
#define APP_SIZE            (FLASH_SIZE - BOOTLOADER_SIZE)
#define PAGE_SIZE            0x0100     
static uint8_t flash[FLASH_SIZE];
#define META_SIZE   8
#define META_ADDR  (APP_START + APP_SIZE - META_SIZE)
static uint32_t crc32(const uint8_t *data, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++)
            crc = (crc >> 1) ^ (0xEDB88320u & (-(int32_t)(crc & 1)));
    }
    return ~crc;
}
void flash_erase_app(void)
{
    printf("[FLASH] Erasing application region (0x%04X - 0x%04X)...\n",
           APP_START, APP_START + APP_SIZE - 1);
    memset(&flash[APP_START], 0xFF, APP_SIZE);   /* erased flash = 0xFF */
}
void flash_write(uint32_t addr, const uint8_t *data, uint32_t len)
{
    if (addr < APP_START || addr + len > APP_START + APP_SIZE) {
        printf("[FLASH] ERROR: write outside app region rejected!\n");
        return;
    }
    printf("[FLASH] Writing %u bytes at 0x%04X\n", len, addr);
    memcpy(&flash[addr], data, len);
}
void flash_program_app(const uint8_t *app_image, uint32_t app_len)
{
    flash_erase_app();
    uint32_t written = 0;
    while (written < app_len) {
        uint32_t chunk = (app_len - written) > PAGE_SIZE
                              ? PAGE_SIZE : (app_len - written);
        flash_write(APP_START + written, &app_image[written], chunk);
        written += chunk;
    }
    uint32_t crc = crc32(app_image, app_len);
    uint8_t meta[META_SIZE];
    memcpy(&meta[0], &app_len, 4);
    memcpy(&meta[4], &crc, 4);
    flash_write(META_ADDR, meta, META_SIZE);
    printf("[FLASH] Program complete. length=%u crc=0x%08X\n", app_len, crc);
}
int flash_verify_app(void)
{
    uint32_t stored_len, stored_crc;
    memcpy(&stored_len, &flash[META_ADDR], 4);
    memcpy(&stored_crc, &flash[META_ADDR + 4], 4);
    if (stored_len == 0xFFFFFFFFu || stored_len > (APP_SIZE - META_SIZE)) {
        printf("[VERIFY] No valid app metadata found.\n");
        return 0;
    }
    uint32_t actual_crc = crc32(&flash[APP_START], stored_len);
    printf("[VERIFY] Stored CRC=0x%08X  Computed CRC=0x%08X\n",
           stored_crc, actual_crc);
    return (actual_crc == stored_crc);
}
void jump_to_application(void)
{
    if (!flash_verify_app()) {
        printf("[BOOT] CRC check failed -> staying in bootloader "
               "(refusing to jump).\n");
        return;
    }
    printf("[BOOT] CRC OK. Relocating vector table to 0x%04X\n", APP_START);
    printf("[BOOT] Setting stack pointer from app image...\n");
    printf("[BOOT] >>> Jumping to application <<<\n");
}
int main(void)
{
    memset(flash, 0xFF, FLASH_SIZE);  
    printf("=== Case 1: Jump with no app flashed ===\n");
    jump_to_application();
    printf("\n=== Case 2: Flash a valid app image and jump ===\n");
    uint8_t fake_app[300];
    for (uint32_t i = 0; i < sizeof(fake_app); i++)
        fake_app[i] = (uint8_t)(i & 0xFF);   
    flash_program_app(fake_app, sizeof(fake_app));
    jump_to_application();
    printf("\n=== Case 3: Corrupt the image and try again ===\n");
    flash[APP_START + 5] ^= 0xFF;   
    jump_to_application();
    return 0;
}