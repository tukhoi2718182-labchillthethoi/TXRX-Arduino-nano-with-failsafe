
#include <SPI.h>
#include <RF24.h>
#include <Servo.h>

RF24 radio(9, 10);
const byte address[6] = "RC001";

struct ControlData {
  uint16_t ch[8];
};

ControlData data;

// CH1 - CH8
const byte outputPins[8] = {
  0, 2, 3, 4, 5, 6, 7, 8
};

Servo channel[8];

// Failsafe
const unsigned long FAILSAFE_TIME = 500;
unsigned long lastReceiveTime = 0;

bool radioConnected = false;

void setFailsafe() {

  for (int i = 0; i < 6; i++) {
    data.ch[i] = 1500;
  }

  data.ch[6] = 1000;
  data.ch[7] = 1000;
}

void outputChannels() {

  for (int i = 0; i < 8; i++) {

    data.ch[i] = constrain(
      data.ch[i], 1000, 2000
    );

    channel[i].writeMicroseconds(data.ch[i]);
  }
}

void setup() {

  // Không dùng Serial vì D0 là CH1

  setFailsafe();

  for (int i = 0; i < 8; i++) {
    channel[i].attach(outputPins[i]);
  }

  outputChannels();

  if (!radio.begin()) {
    while (1);
  }

  radio.setAddressWidth(5);
  radio.setChannel(100);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setAutoAck(true);
  radio.setPayloadSize(sizeof(data));

  radio.openReadingPipe(1, address);
  radio.startListening();

  lastReceiveTime = millis();
}

void loop() {

  // Nhận dữ liệu từ TX
  if (radio.available()) {

    ControlData incoming;

    while (radio.available()) {
      radio.read(&incoming, sizeof(incoming));
    }

    bool valid = true;

    for (int i = 0; i < 8; i++) {
      if (incoming.ch[i] < 1000 ||
          incoming.ch[i] > 2000) {
        valid = false;
      }
    }

    if (valid) {
      data = incoming;
      lastReceiveTime = millis();
      radioConnected = true;
    }
  }

  // Kiểm tra mất kết nối
  if (millis() - lastReceiveTime > FAILSAFE_TIME) {

    radioConnected = false;
    setFailsafe();
  }

  // Xuất tín hiệu 8 kênh
  outputChannels();
}
