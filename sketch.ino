#include <Servo.h>

Servo goleiro;
const int pinoJoystick = A0;   // ENTRADA: eixo do joystick
const int pinoServo = 9;       // SAIDA: sinal para o servo

// Faixa da zona morta (centro do joystick)
// Ajuste esses valores depois de olhar o Monitor Serial
const int zonaMortaMin = 480;
const int zonaMortaMax = 540;

void setup() {
  Serial.begin(9600);          // SAIDA: inicia o monitor serial
  goleiro.attach(pinoServo);

  // Inicia o jogo com o goleiro em pe (centro)
  goleiro.write(90);
  delay(500);                  // Meio segundo para estabilizar
}

void loop() {
  // ENTRADA: le a posicao do polegar no joystick (0 a 1023)
  int valorJoystick = analogRead(pinoJoystick);

  int anguloServo;

  // CONDICIONAL: zona morta no centro do joystick
  if (valorJoystick > zonaMortaMin && valorJoystick < zonaMortaMax) {
    // Joystick parado: goleiro fica em pe (90 graus)
    anguloServo = 90;
  } else {
    // Joystick em uso: mapeia para a amplitude segura do servo (15 a 165 graus)
    anguloServo = map(valorJoystick, 0, 1023, 15, 165);
  }

  // SAIDA: move o goleiro
  goleiro.write(anguloServo);

  // SAIDA: mostra os valores no monitor serial
  Serial.print("Joystick: ");
  Serial.print(valorJoystick);
  Serial.print(" | Angulo: ");
  Serial.println(anguloServo);

  // Atraso minimo para o movimento ficar fluido
  delay(15);
}
