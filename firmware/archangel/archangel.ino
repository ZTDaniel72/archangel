#include "config.h"
#include "receiver.h"
#include "outputs.h"
#include "imu.h"
#include "led.h"
#include "webui.h"
#include "sdlog.h"
#include "loralink.h"

void setup() {
    Serial.begin(115200);
    pinMode(2, OUTPUT);  digitalWrite(2, HIGH);  
    pinMode(26, OUTPUT); digitalWrite(26, HIGH);   
    rxInit();
    outputsInit();
    ledInit();
    ledSet(0,0,1);
    Serial.println("stay still, calibrating IMU...");
    imuInit();
    webuiInit();
    Serial.println("wifi up: connect to ARCHANGEL, open 192.168.4.1");
    Serial.println(sdInit() ? "Sd logging" : "sd fail");
    Serial.println(loraInit() ? "LoRa TX ready" : "LoRa FAIL - check wiring");
    Serial.println("online, ready for start");
}

static uint16_t applyRate(uint16_t pulse, float rate) {
    int centered = (int)pulse - PULSE_MID;
    return (uint16_t)(PULSE_MID + centered * rate);
}

static float pidStep(float target, float measured, float rate, float &integ) {
  float err = target - measured;
  integ += err * (1.0f / LOOP_HZ);
  integ = constrain(integ, -PID_ILIMIT, PID_ILIMIT);
  return PID_KP * err + PID_KI * integ - PID_KD * rate;
}

void loop() {
  webuiUpdate();
  static uint32_t lastRun = 0;
  if (millis() - lastRun < (1000 / LOOP_HZ)) return;
  lastRun = millis();
  imuUpdate();

  uint16_t roll  = rxGet(RX_ROLL);
  uint16_t pitch = rxGet(RX_PITCH);
  uint16_t thr   = rxGet(RX_THROTTLE);
  uint16_t aux   = rxGet(RX_AUX);
  uint16_t rudd  = rxGet(RX_RUDD);

  uint16_t ailL, ailR, ruddL, ruddR;

  static float rollInteg = 0, pitchInteg = 0;

  if (rxHealthy()) {
    
    rudd = applyRate(rudd, RATE_GENTLE);
    float rollTarget = ((int)roll - PULSE_MID) / 500.0f * PID_MAXANGLE;
    float pitchTarget = ((int)pitch - PULSE_MID) / 500.0f * PID_MAXANGLE;
    int rollOut = (int)pidStep(rollTarget, imuRoll(), imuRollRate(), rollInteg);
    int pitchOut = (int)pidStep(pitchTarget, imuPitch(), imuPitchRate(), pitchInteg);
    roll = (uint16_t)constrain(PULSE_MID + rollOut, PULSE_MIN, PULSE_MAX);
    pitch = (uint16_t)constrain(PULSE_MID + pitchOut, PULSE_MIN, PULSE_MAX);
    

    int ruddDefl = (int)rudd - PULSE_MID;
    ruddL = (uint16_t)((int)pitch + ruddDefl);
    ruddR = (uint16_t)((int)pitch - ruddDefl);
    ailL = roll;
    ailR = (uint16_t)(2 * PULSE_MID - roll);
    static uint16_t pAilL=PULSE_MID, pAilR=PULSE_MID, pRuddL=PULSE_MID, pRuddR=PULSE_MID;
    const int SLEW = 25; 
    ailL  = pAilL  + constrain((int)ailL  - pAilL,  -SLEW, SLEW);
    ailR  = pAilR  + constrain((int)ailR  - pAilR,  -SLEW, SLEW);
    ruddL = pRuddL + constrain((int)ruddL - pRuddL, -SLEW, SLEW);
    ruddR = pRuddR + constrain((int)ruddR - pRuddR, -SLEW, SLEW);
    pAilL=ailL; pAilR=ailR; pRuddL=ruddL; pRuddR=ruddR;
    outputsWrite(ailL, ailR, ruddL, ruddR, thr);
  } else {
    ailL = ailR = ruddL = ruddR = FAILSAFE_SURFACE;
    thr = FAILSAFE_THROTTLE;
    outputsFailsafe();
  }
  static uint32_t lastSd = 0;
  if (millis() - lastSd >= 100) {
    lastSd = millis();
    sdLog(imuRoll(), imuPitch(), imuAlt(), thr, rxHealthy());
  }
  static char tel[96];
  static uint32_t lastPrint = 0;
  if (millis() - lastPrint > 100){
    lastPrint = millis();
    snprintf(tel, sizeof(tel),
      "ABN,%u,%u,%u,%u,%u,%u,%u,%u,%u,%d,%.1f,%.1f,%.1f",
      roll, pitch, thr, rudd, aux, ailL, ailR, ruddL, ruddR, (int)rxHealthy(), imuRoll(), imuPitch(), imuAlt());
    Serial.println(tel);
  }
  static uint32_t lastLora = 0;
  if (millis() - lastLora >= 250) {
    lastLora = millis();
    loraSend(tel);
  }
  webuiSet(imuRoll(), imuPitch(), imuAlt(), thr, rxHealthy());
  if (!rxHealthy()) ledSet(0,1,0);
  else ledSet(1,0,0);

  
}
