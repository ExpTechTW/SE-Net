#ifndef MPU_MANAGER_H
#define MPU_MANAGER_H

#include "Config.h"
#include "Utility.h"

#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <esp_task_wdt.h>

extern Adafruit_MPU6050 mpu;

extern SemaphoreHandle_t dataReady;

extern volatile bool readMPUFlag;
extern volatile int currentIndex;

extern float *currentX, *currentY, *currentZ;
extern float AvgX, AvgY, AvgZ;

extern int64_t *currentTimestamp;

void IRAM_ATTR onTimer();
void readMPU();

#endif
