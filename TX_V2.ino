
#include <SPI.h>
#include <RF24.h>

// =================================================
// NRF24L01
// =================================================

RF24 radio(9, 10);  // CE, CSN

const byte address[6] = "RC001";

// =================================================
// DATA TRANSMISSION
// =================================================

struct ControlData {
  uint16_t ch[8];
};

ControlData data;

// =================================================
// INPUT PINS
// =================================================

// CH1 - CH6
const byte analogPin[6] = {
  A0, A1, A2, A3, A4, A5
};

// CH7 - CH8
const byte switchPin[2] = {
  7, 8
};

// Trim CH1, CH2, CH3
// CH1: D1 tăng, D2 giảm
// CH2: D3 tăng, D4 giảm
// CH3: D5 tăng, D6 giảm

const byte trimPin[6] = {
  1, 2, 3, 4, 5, 6
};

// =================================================
// TRIM SETTINGS
// =================================================

int trim[3] = {0, 0, 0};

const int TRIM_STEP = 10;
const int TRIM_LIMIT = 300;

// Thời gian giữa các lần thay đổi Trim
const unsigned long TRIM_INTERVAL = 30;

// =================================================
// PWM SETTINGS
// =================================================

const int PWM_MIN = 1000;
const int PWM_MAX = 2000;

// Đảo chiều joystick nếu cần
const bool reverseCH[4] = {
  false, false, false, false
};

// =================================================
// TRIM CONTROL VARIABLES
// =================================================

unsigned long lastTrimTime[6] = {0};

bool trimPressed[6] = {
  false, false, false,
  false, false, false
};

bool lastTrimReading[6] = {
  HIGH, HIGH, HIGH,
  HIGH, HIGH, HIGH
};

bool stableTrimState[6] = {
  HIGH, HIGH, HIGH,
  HIGH, HIGH, HIGH
};

unsigned long debounceTime[6] = {0};

const unsigned long DEBOUNCE_DELAY = 20;

// =================================================
// UPDATE TRIM
// =================================================

void updateTrim() {

  for (int i = 0; i < 6; i++) {

    bool reading = digitalRead(trimPin[i]);

    if (reading != lastTrimReading[i]) {
      debounceTime[i] = millis();
    }

    if (millis() - debounceTime[i] >= DEBOUNCE_DELAY) {

      if (reading != stableTrimState[i]) {

        stableTrimState[i] = reading;

        if (stableTrimState[i] == LOW) {

          trimPressed[i] = true;

          // Tăng/giảm ngay khi nhấn
          lastTrimTime[i] = millis() - TRIM_INTERVAL;

        } else {

          trimPressed[i] = false;

        }
      }
    }

    lastTrimReading[i] = reading;

    // Nhấn giữ: thay đổi liên tục
    if (trimPressed[i]) {

      if (millis() - lastTrimTime[i] >= TRIM_INTERVAL) {

        int channel = i / 2;

        if (i % 2 == 0) {
          // Trim tăng
          trim[channel] += TRIM_STEP;
        } else {
          // Trim giảm
          trim[channel] -= TRIM_STEP;
        }

        trim[channel] = constrain(
          trim[channel],
          -TRIM_LIMIT,
          TRIM_LIMIT
        );

        lastTrimTime[i] = millis();
      }
    }
  }
}

// =================================================
// READ ANALOG CHANNELS
// =================================================

void readAnalogChannels() {

  for (int i = 0; i < 6; i++) {

    int raw = analogRead(analogPin[i]);

    // Đảo chiều joystick
    if (i < 4 && reverseCH[i]) {
      raw = 1023 - raw;
    }

    int pwm = map(
      raw,
      0,
      1023,
      PWM_MIN,
      PWM_MAX
    );

    // Áp dụng Trim CH1, CH2, CH3
    if (i < 3) {
      pwm += trim[i];
    }

    data.ch[i] = constrain(
      pwm,
      PWM_MIN,
      PWM_MAX
    );
  }
}

// =================================================
// READ SWITCHES
// =================================================

void readSwitches() {

  // Công tắc gạt sử dụng INPUT_PULLUP

  data.ch[6] =
    (digitalRead(switchPin[0]) == LOW)
    ? 2000 : 1000;

  data.ch[7] =
    (digitalRead(switchPin[1]) == LOW)
    ? 2000 : 1000;
}

// =================================================
// NRF24 INITIALIZATION
// =================================================

void setupRadio() {

  if (!radio.begin()) {
    while (1);
  }

  radio.setAddressWidth(5);

  radio.setChannel(100);

  radio.setDataRate(RF24_250KBPS);

  radio.setPALevel(RF24_PA_LOW);

  radio.setAutoAck(true);

  radio.setRetries(5, 15);

  radio.setPayloadSize(sizeof(data));

  radio.openWritingPipe(address);

  radio.stopListening();
}

// =================================================
// SETUP
// =================================================

void setup() {

  // Không sử dụng Serial vì D1 là Trim CH1

  // Cấu hình Trim
  for (int i = 0; i < 6; i++) {
    pinMode(trimPin[i], INPUT_PULLUP);
  }

  // Cấu hình công tắc
  for (int i = 0; i < 2; i++) {
    pinMode(switchPin[i], INPUT_PULLUP);
  }

  // Giá trị ban đầu
  for (int i = 0; i < 8; i++) {
    data.ch[i] = 1500;
  }

  setupRadio();
}

// =================================================
// MAIN LOOP
// =================================================

void loop() {

  // 1. Đọc nút Trim
  updateTrim();

  // 2. Đọc joystick và biến trở
  readAnalogChannels();

  // 3. Đọc công tắc
  readSwitches();

  // 4. Truyền dữ liệu
  radio.write(&data, sizeof(data));

  delay(20);
}
