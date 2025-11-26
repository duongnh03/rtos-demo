/* * Startup Code tối giản cho Cortex-M3 (LM3S6965) 
 * Thiết lập Vector Table và Reset Handler
 */

#include <stdint.h>

/* Định nghĩa các biến đánh dấu bộ nhớ từ Linker Script */
extern uint32_t _etext;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack; // Top of stack

/* Main program entry point */
extern int main(void);

/* * FreeRTOS Interrupt Handlers (Tên chuẩn CMSIS)
 * FreeRTOSConfig.h đã map các hàm vPort... sang tên này trong port.c
 */
extern void SVC_Handler(void);
extern void PendSV_Handler(void);
extern void SysTick_Handler(void);

/* Reset Handler - Hàm chạy đầu tiên khi bật nguồn */
void Reset_Handler(void) {
    // 1. Copy dữ liệu từ Flash sang RAM (biến có khởi tạo)
    uint32_t *pSrc = &_etext;
    uint32_t *pDest = &_sdata;
    while (pDest < &_edata) {
        *pDest++ = *pSrc++;
    }

    // 2. Xóa vùng BSS (biến 0) về 0
    pDest = &_sbss;
    while (pDest < &_ebss) {
        *pDest++ = 0;
    }

    // 3. Nhảy vào hàm main
    main();
    
    // Vòng lặp vô tận nếu main trả về
    while(1);
}

/* Default Handler cho các interrupt chưa định nghĩa */
void Default_Handler(void) {
    while (1);
}

/* Vector Table - Đặt tại địa chỉ 0x00000000 */
__attribute__((section(".isr_vector")))
const void *vector_table[] = {
    (void *)&_estack,      // Initial Stack Pointer
    Reset_Handler,         // Reset Handler
    Default_Handler,       // NMI Handler
    Default_Handler,       // Hard Fault Handler
    Default_Handler,       // MPU Fault Handler
    Default_Handler,       // Bus Fault Handler
    Default_Handler,       // Usage Fault Handler
    0, 0, 0, 0,            // Reserved
    SVC_Handler,           // SVCall Handler (FreeRTOS dùng tên này)
    Default_Handler,       // Debug Monitor
    0,                     // Reserved
    PendSV_Handler,        // PendSV Handler (FreeRTOS dùng tên này)
    SysTick_Handler,       // SysTick Handler (FreeRTOS dùng tên này)
};