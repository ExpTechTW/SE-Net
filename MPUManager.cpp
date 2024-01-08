#include "MPUManager.h"

static void calculateAcceleration(float& avgValue, float accelerationValue) {
  if (avgValue == 0) {
    avgValue = accelerationValue * 100;
  }
  avgValue = avgValue * 999 / 1000 + accelerationValue * 100 / 1000;
}

void IRAM_ATTR onTimer() {
  readMPUFlag = true;
}

void readMPU() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  if (currentIndex == 0) *currentTimestamp = now();

  calculateAcceleration(AvgX, a.acceleration.x);
  calculateAcceleration(AvgY, a.acceleration.y);
  calculateAcceleration(AvgZ, a.acceleration.z);

  currentX[currentIndex] = a.acceleration.x * 100 - AvgX;
  currentY[currentIndex] = a.acceleration.y * 100 - AvgY;
  currentZ[currentIndex] = a.acceleration.z * 100 - AvgZ;

  Serial.print(currentX[currentIndex]);
  Serial.print(" ");
  Serial.print(currentY[currentIndex]);
  Serial.print(" ");
  Serial.println(currentZ[currentIndex]); 

  currentIndex++;

  if (currentIndex == DATA_SIZE) xSemaphoreGive(dataReady);

  readMPUFlag = false;
}
