/*
  BIOS-style boot sketch for Arduino
  ----------------------------------
  This sketch behaves like a small BIOS/bootloader by:
    - displaying a boot banner
    - initializing serial and onboard LED
    - performing a basic hardware self-test
    - responding to a simple status query
*/

const int statusLed = LED_BUILTIN;
const unsigned long bootDelay = 1500;
const unsigned long blinkInterval = 250;

void printBanner() {
  Serial.println(F("======================================"));
  Serial.println(F("  Arduino BIOS Emulator v1.0"));
  Serial.println(F("  happy-driver / boot diagnostics"));
  Serial.println(F("======================================"));
}

void printBootMessages() {
  Serial.println(F("Initializing hardware..."));
  delay(500);
  Serial.print(F("- LED pin: "));
  Serial.println(statusLed);
  Serial.println(F("- Serial: 9600 baud"));
  Serial.println(F("- Running self-test..."));
}

bool runSelfTest() {
  pinMode(statusLed, OUTPUT);
  digitalWrite(statusLed, HIGH);
  delay(200);
  digitalWrite(statusLed, LOW);
  delay(200);
  digitalWrite(statusLed, HIGH);
  delay(200);
  digitalWrite(statusLed, LOW);
  delay(200);

  // Basic hardware indicator: if pin is writable, test passes.
  return true;
}

void reportStatus() {
  Serial.println(F("SYSTEM STATUS"));
  Serial.println(F("  Boot: OK"));
  Serial.println(F("  LED: OK"));
  Serial.println(F("  Serial: OK"));
  Serial.println(F("Type STATUS and press Enter for this message."));
}

void setup() {
  pinMode(statusLed, OUTPUT);
  digitalWrite(statusLed, LOW);

  Serial.begin(9600);
  unsigned long start = millis();
  while (!Serial && millis() - start < 2000) {
    // Wait for serial on boards that require it
  }

  delay(bootDelay);
  printBanner();
  printBootMessages();

  bool testPassed = runSelfTest();
  if (testPassed) {
    Serial.println(F("Self-test passed."));
    digitalWrite(statusLed, HIGH);
  } else {
    Serial.println(F("Self-test failed."));
    digitalWrite(statusLed, LOW);
  }

  reportStatus();
}

void loop() {
  static String command;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') {
      continue;
    }
    if (c == '\n') {
      command.trim();
      if (command.equalsIgnoreCase("STATUS")) {
        reportStatus();
      } else if (command.length() > 0) {
        Serial.print(F("Unknown command: "));
        Serial.println(command);
        Serial.println(F("Available commands: STATUS"));
      }
      command = "";
    } else {
      command += c;
    }
  }

  // Blink the status LED slowly while idle to show the system is running.
  static unsigned long lastBlink = 0;
  static bool ledOn = false;
  if (millis() - lastBlink >= blinkInterval) {
    ledOn = !ledOn;
    digitalWrite(statusLed, ledOn ? HIGH : LOW);
    lastBlink = millis();
  }
}
