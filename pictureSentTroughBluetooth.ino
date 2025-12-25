#include "setup.h"

BluetoothSerial SerialBT;

void setup() {
  doBoringSetupStuff();
  Serial.begin(115200);
  SerialBT.begin(device_name); // Bluetooth device name
  Serial.printf("The device with name \"%s\" is started.\nNow you can pair it with Bluetooth!\n", device_name.c_str());
}

void loop() {
  if (SerialBT.available()) {
    String input = SerialBT.readString();
    Serial.println(input);
    if (input == "p\n") {
      Serial.write("will take a photo and send it through bluetooth\n");

      camera_fb_t * fb = NULL;

      // Take Picture with Camera
      fb = esp_camera_fb_get();  
      if (!fb) {
        Serial.println("Camera capture failed");
        return;
      }

      // Notify size of incoming picture
      SerialBT.print("picture arriving," + String(fb->len));

      // Send the picture through Bluetooth
      SerialBT.write(fb->buf, fb->len);
      SerialBT.print("finished sending picture.\n");
      Serial.write("done\n");

      // Return frame buffer
      esp_camera_fb_return(fb); 

      // Turns off the ESP32-CAM on-board LED (GPIO 4)
      pinMode(4, OUTPUT);
      digitalWrite(4, LOW);
      rtc_gpio_hold_en(GPIO_NUM_4);
    }

    SerialBT.print(input);
  }

  // if (SerialBT.available()) {
  //   Serial.write(SerialBT.read());
  // }
  delay(20);
}
