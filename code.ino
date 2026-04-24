#include <IRremote.hpp>

const int relay_1 = 12;
const int relay_2 = 11;
const int relay_3 = 10;
const int relay_4 = 9;

#define IR_RECEIVE_PIN 3

int toggleState_1 = 0; 
int toggleState_2 = 0; 
int toggleState_3 = 0; 
int toggleState_4 = 0;

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  pinMode(relay_1, OUTPUT);
  pinMode(relay_2, OUTPUT);
  pinMode(relay_3, OUTPUT);
  pinMode(relay_4, OUTPUT);
}

void relayOnOff(int relay) {
  switch(relay){
    case 1:
      digitalWrite(relay_1, !toggleState_1);
      toggleState_1 = !toggleState_1;
      break;

    case 2:
      digitalWrite(relay_2, !toggleState_2);
      toggleState_2 = !toggleState_2;
      break;

    case 3:
      digitalWrite(relay_3, !toggleState_3);
      toggleState_3 = !toggleState_3;
      break;

    case 4:
      digitalWrite(relay_4, !toggleState_4);
      toggleState_4 = !toggleState_4;
      break;

    default:
      break;
  }
}

void loop() {

  if (IrReceiver.decode()) {

    uint32_t receivedCode = IrReceiver.decodedIRData.decodedRawData;
    Serial.println(receivedCode, HEX);

    switch(receivedCode) {
      case 0x14EB58A7:
        relayOnOff(1);
        break;

      case 0x14EB8877:
        relayOnOff(2);
        break;

      case 0x14EB906F:
        relayOnOff(3);
        break;

      case 0x14EBD827:
        relayOnOff(4);
        break;

      default:
        break;
    }

    IrReceiver.resume();
  }
}
