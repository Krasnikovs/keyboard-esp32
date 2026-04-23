#include <Arduino.h>

#include <WiFi.h>
#include <esp_now.h>

#include "inputs.hpp"

// #include <Wire.h>
// #include <driver/adc.h> 

// #define MPU_SDA 5
// #define MPU_SCL 4

// Adafruit_MPU6050 mpu;

// REPLACE WITH YOUR RECEIVER MAC Address
// f0:f5:bd:c9:66:50
// f0:f5:bd:c9:59:b0
// f0:f5:bd:c9:59:b0 publisher
// cc:ba:97:12:08:1c esp32s3
uint8_t broadcastAddress[] = {0xcc, 0xba, 0x97, 0x12, 0x08, 0x1c}; //
// uint8_t broadcastAddress[] = {0xf0, 0xf5, 0xbd, 0xc9, 0x66, 0x50};

// #include "MPU.cpp"
#define b_pin 5
#define a_pin 10
// #define Pin_8 9

uint8_t input_pins[4] = {4,5,6,7};
uint8_t output_pins[3] = {1,2,42};

typedef struct struct_msg_char {
  uint16_t msg_char_;
  int modifier;
} struct_msg_char;

typedef struct struct_message {
  int print_msg;
  struct_msg_char msg[2];
//   uint16_t msg_char_;
  int msg_count;
} struct_message;

struct_message testData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
//   Serial.print("\rLast Packet Send Status:\t");
  if (status == ESP_NOW_SEND_SUCCESS) {
	// Serial.print("\rTest:\t");
	digitalWrite(8, HIGH);
  } else {
	digitalWrite(8, LOW);
  }
//   Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
//   digitalWrite(8, LOW);
}
int val = 0;
// int msg_count=0;

void setup() {
	// Serial.begin(115200);

	// Wire.begin(MPU_SDA, MPU_SCL, 400000U);
	// Wire.setClock(400000);
	
	// pinMode(Power_pin, OUTPUT);
	for (int i = 0; i < sizeof(input_pins)/sizeof(input_pins[0]); i++) {
		pinMode(input_pins[i], INPUT_PULLDOWN);
	}
	 
	// pinMode(2,INPUT_PULLDOWN);

	for (int i = 0; i < sizeof(output_pins)/sizeof(output_pins[0]); i++) {
		pinMode(output_pins[i], OUTPUT);
	}
	// pinMode(4, OUTPUT); 
	// pinMode(b_pin, OUTPUT);
	// digitalWrite(8, LOW);
	// pinMode(8, OUTPUT);

	// while (!Serial) {
	// 	delay(10);
	// }
	// Serial.println("Starting.....");
	WiFi.mode(WIFI_STA);
	// // delay(5000);
	
	
	// Serial.println("Trying to init esp-now");
	if (esp_now_init() != ESP_OK) {
		// Serial.println("Error initializing ESP-NOW");
		return;
	} else {
		// Serial.println("Succsefull initializing ESP-NOW");
	}

	esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent));

	peerInfo.channel = 0;  
	peerInfo.encrypt = false;
	memcpy(peerInfo.peer_addr, broadcastAddress, 6);
	if (esp_now_add_peer(&peerInfo) != ESP_OK){
		// Serial.println("Failed to add peer");
		return;
	}
	// Serial.println("Ready.");
}

void loop() {
	testData.msg_count = 0;
	// testData.msg_char_ = 0;
	testData.print_msg = 0;

	// digitalWrite(1, HIGH);

	// if (digitalRead(4) == HIGH) {
	// 	testData.print_msg = 1;
	// 	// testData.msg_char[0] = '1';
	// 	testData.msg[0].msg_char_ = 1;
	// 	testData.modifier = 2;
		
	// }
	// if (digitalRead(5) == HIGH) {
	// 	testData.print_msg = 1;
	// 	// testData.msg_char[0] = '2';
	// 	testData.msg[0].msg_char_ = 1;
	// 	testData.modifier = 0;
	// }
	// digitalWrite(1, LOW);

	// digitalWrite(2, HIGH);

	// if (digitalRead(4) == HIGH) {
	// 	testData.print_msg = 1;
	// 	// testData.msg_char[0] = '1';
	// 	testData.msg[0].msg_char_ = 2;
	// 	testData.modifier = 2;
	// }
	// if (digitalRead(5) == HIGH) {
	// 	testData.print_msg = 1;
	// 	// testData.msg_char[0] = '2';
	// 	testData.msg[0].msg_char_ = 2;
	// 	testData.modifier = 0;
	// }
	// digitalWrite(2, LOW);

	for (int i = 0; i < sizeof(output_pins)/sizeof(output_pins[0]); i++) {
	// for (int num : output_pins)
		digitalWrite(output_pins[i], HIGH);
		for (int j = 0; j < sizeof(input_pins)/sizeof(input_pins[0]); j++) {
			if (digitalRead(input_pins[j]) == HIGH && testData.msg_count<2) {
				testData.print_msg = 1;
				// testData.msg_char[0] = '1';
				testData.msg[testData.msg_count].msg_char_ = keys[i][j]; // how to detect
				testData.msg[testData.msg_count].modifier = 0;
				// testData.msg_char_ = keys[i][j]; // how to detect
				testData.msg_count++;
			}
		}
		digitalWrite(output_pins[i], LOW);
	}
	


	// digitalWrite(2, HIGH);

	// if (digitalRead(4) == HIGH) {
	// 	testData.print_msg = 1;
	// 	testData.msg_char[0] = 'e';
	// 	testData.type[0] = 'c';
	// }
	// if (digitalRead(5) == HIGH) {
	// 	testData.print_msg = 1;
	// 	testData.msg_char[0] = '+';
	// 	testData.type[0] = 'c';
	// }
	// digitalWrite(2, LOW);

	esp_err_t result = esp_now_send(0, (uint8_t *) &testData, sizeof(struct_message));
	
	delay(10);
}