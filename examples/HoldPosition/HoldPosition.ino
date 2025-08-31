#include <ACAN_T4.h>
#include "Moteus.h"
#include <math.h>

Moteus moteus1;
const float TARGET_POSITION_RADIANS = M_PI / 2.0f; // 90°

uint32_t nextSend = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  Serial.println("started");

  moteus1.options_.id = 1;
  moteus1.Initialize();

  ACAN_T4FD_Settings settings(1000000, DataBitRateFactor::x1);
  const uint32_t err = ACAN_T4::can3.beginFD(settings);
  if (err == 0) {
    Serial.println("can3 ok");
  } else {
    Serial.print("Error can3: 0x");
    Serial.println(err, HEX);
  }

  moteus1.SetStop();
  delay(100);
}

void loop() {
  uint32_t now = millis();
  if (now < nextSend) return;
  nextSend = now + 20; // 50 Hz

  Moteus::PositionMode::Command cmd;
  cmd.position = TARGET_POSITION_RADIANS;
  cmd.velocity = NaN;
  cmd.kp_scale = 1.0f;
  cmd.kd_scale = 1.0f;
  cmd.maximum_torque = 2.0f; // Nm

  moteus1.SetPosition(cmd);

  const auto &q = moteus1.last_result().values;
  Serial.print("pos: "); Serial.print(q.position * 180.0f / M_PI);
  Serial.print("°, torque: "); Serial.println(q.torque);
}