/*
 * Demo FreeRTOS trên QEMU (LM3S6965 - Cortex M3)
 * 5 Nhiệm vụ (Tasks) hiển thị qua UART
 */

#include <stdio.h>
#include <string.h>
#include <sys/stat.h> 
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* --- Cấu hình phần cứng giả lập cho QEMU LM3S6965 --- */
volatile unsigned int * const UART0DR = (unsigned int *)0x4000C000;

/* --- Syscalls Stubs (Để fix lỗi linker _close, _fstat...) --- */
int _write(int file, char *ptr, int len) {
    for (int i = 0; i < len; i++) {
        *UART0DR = (unsigned int)ptr[i];
    }
    return len;
}

int _close(int file) { return -1; }
int _fstat(int file, struct stat *st) {
    // Fix lỗi IntelliSense báo thiếu S_IFCHR
    #ifndef S_IFCHR
    #define S_IFCHR 0020000
    #endif
    st->st_mode = S_IFCHR;
    return 0;
}
int _isatty(int file) { return 1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }

/* --- Các biến toàn cục và Handle --- */
SemaphoreHandle_t xPrintMutex;

void vPrintString(const char *format) {
     if (xPrintMutex != NULL) {
        if (xSemaphoreTake(xPrintMutex, (TickType_t)100) == pdTRUE) {
            printf("%s", format);
            xSemaphoreGive(xPrintMutex);
        }
    }
 }

/* --- Định nghĩa 5 Nhiệm vụ (Tasks) --- */

void vTaskSensorEmergency(void *pvParameters) {
    (void)pvParameters; // Fix warning unused variable
    for (;;) {
        vPrintString("[TASK 1] !!! CANH BAO KHAN CAP !!!\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vTaskTempSensor(void *pvParameters) {
    (void)pvParameters;
    int temp = 25;
    char buffer[50];
    for (;;) {
        temp = (temp + 1) % 100;
        snprintf(buffer, 50, "[TASK 2] Nhiet do hien tai: %d C\n", temp);
        vPrintString(buffer);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

// void vTaskMathProcess(void *pvParameters) {
//     (void)pvParameters;
//     int count = 0;
//     char buffer[50];
//     for (;;) {
//         count++;
//         snprintf(buffer, 50, "[TASK 3] Dang xu ly du lieu: %d\n", count * 10);
//         vPrintString(buffer);
//         vTaskDelay(pdMS_TO_TICKS(30));
//     }
// }

void vTaskSystemStatus(void *pvParameters) {
    (void)pvParameters;
    for (;;) {
        UBaseType_t uxHighWaterMark = uxTaskGetStackHighWaterMark(NULL);
        char buffer[60];
        snprintf(buffer, 60, "[TASK 3] Monitor: Stack con lai %lu words\n", uxHighWaterMark);
        vPrintString(buffer);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void vTaskBlinky(void *pvParameters) {
    (void)pvParameters;
    for (;;) {
        vPrintString("[TASK 4] ...Led Blink...\n");
        vTaskDelay(pdMS_TO_TICKS(4000));
    }
}

/* --- Main Function --- */
int main(void) {
    xPrintMutex = xSemaphoreCreateMutex();

    printf("\n--- KHOI DONG DEMO FREERTOS TREN QEMU ---\n");

    xTaskCreate(vTaskSensorEmergency, "Emergency", 512, "Task1", 3, NULL);
    xTaskCreate(vTaskTempSensor, "Temp", 512, "Task2", 2, NULL);
    xTaskCreate(vTaskSystemStatus, "Status", 512, "Task3", 1, NULL);
    xTaskCreate(vTaskBlinky, "Blink", 512, "Task4", 0, NULL);

    printf("Bat dau Scheduler...\n");
    vTaskStartScheduler();

    for (;;);
    return 0;
}

void vApplicationMallocFailedHook(void) {
    for(;;);
}

void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName) {
    (void) pcTaskName;
    (void) pxTask;
    for(;;);
}   