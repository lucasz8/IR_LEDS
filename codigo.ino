#include <IRremote.hpp>

#define IR_PIN  11
#define LED1    9
#define LED2    10
#define LED3    6

#define BTN_1        0xBA45FF00
#define BTN_2        0xB946FF00
#define BTN_3        0xB847FF00
#define BTN_OFF      0xE916FF00
#define BTN_MAIS     0xE718FF00
#define BTN_MENOS    0xC5DD342E
#define BTN_ONDA     0xF20DFF00



bool estado1 = false, estado2 = false, estado3 = false;
bool modoOnda = false;
int brilho = 128;


float ondaFase = 0;
unsigned long ultimoFrame = 0;

void aplicarBrilho(int b) {
  if (estado1) analogWrite(LED1, b); else analogWrite(LED1, 0);
  if (estado2) analogWrite(LED2, b); else analogWrite(LED2, 0);
  if (estado3) analogWrite(LED3, b); else analogWrite(LED3, 0);
}

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
}

void loop() {

  if (IrReceiver.decode()) {
    uint32_t codigo = IrReceiver.decodedIRData.decodedRawData;

    switch (codigo) {
      case BTN_1:   estado1 = !estado1; break;
      case BTN_2:   estado2 = !estado2; break;
      case BTN_3:   estado3 = !estado3; break;
      case BTN_OFF:
        estado1 = estado2 = estado3 = false;
        modoOnda = false;
        break;
      case BTN_MAIS:
        brilho = min(255, brilho + 25);
        break;
      case BTN_MENOS:
        brilho = max(10, brilho - 25);
        break;
      case BTN_ONDA:
        modoOnda = !modoOnda;  
        break;
    }

    if (!modoOnda) aplicarBrilho(brilho);
    IrReceiver.resume();
  }


  if (modoOnda && millis() - ultimoFrame > 20) {
    ultimoFrame = millis();
    ondaFase += 0.08;  


    int b = (int)(127.5 + 117.5 * sin(ondaFase));
    b = constrain(b, 10, 255);

    aplicarBrilho(b);
  }
}