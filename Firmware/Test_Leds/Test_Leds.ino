// =====================================================================
//  Test de reloj multiplexado 6 dígitos 7 segmentos (cátodo común)
//  ESP32 + 74HC595 + transistores BC548 (SEL activos en HIGH)
//  Segmentos a..g activos en HIGH
// =====================================================================

#include <Arduino.h>

// ---------- Pines 74HC595 ----------
const uint8_t PIN_SER   = 23;   // Datos serie
const uint8_t PIN_SRCLK = 18;   // Clock de desplazamiento
const uint8_t PIN_RCLK  = 5;    // Latch (RCLK)

// ---------- Selección de dígitos (SEL1..SEL6) ----------
const uint8_t NUM_DIG = 6;
const uint8_t PIN_SEL[NUM_DIG] = {13, 12, 14, 27, 4, 15};

// ---------- Separadores (D1–D4) ----------
const uint8_t PIN_SEPARADORES = 2;

// ---------- Pulsadores (por ahora sin función) ----------
const uint8_t PIN_MODE = 32;
const uint8_t PIN_INC  = 33;
const uint8_t PIN_DEC  = 25;
const uint8_t PIN_SET  = 26;

// ---------- Mapa de bits del 74HC595 ----------
// Q0=a, Q1=b, Q2=c, Q3=d, Q4=e, Q5=f, Q6=g, Q7=dp (ajustar si el cableado difiere)
const uint8_t PATRON_8 = 0b01111111;   // "8" = a..g encendidos (sin punto)
// Si querés también el punto decimal: 0b11111111

// ---------- Temporización ----------
const uint32_t TIEMPO_DIGITO_US = 2000; // 2 ms por dígito -> ~83 Hz de refresco

// Buffer con el patrón de cada dígito: 888888
uint8_t buffer[NUM_DIG] = {PATRON_8, PATRON_8, PATRON_8, PATRON_8, PATRON_8, PATRON_8};

// ---------- Funciones auxiliares ----------
void apagarTodosLosDigitos() {
  for (uint8_t i = 0; i < NUM_DIG; i++) {
    digitalWrite(PIN_SEL[i], LOW);
  }
}

void enviarSegmentos(uint8_t patron) {
  digitalWrite(PIN_RCLK, LOW);
  shiftOut(PIN_SER, PIN_SRCLK, MSBFIRST, patron);
  digitalWrite(PIN_RCLK, HIGH);   // Pasa los datos a las salidas Q0..Q7
}

// Recorre los 6 dígitos (multiplexado)
void refrescarDisplay() {
  for (uint8_t i = 0; i < NUM_DIG; i++) {
    apagarTodosLosDigitos();        // Apaga antes de cambiar datos (evita fantasmas)
    enviarSegmentos(buffer[i]);     // Segmentos del dígito i
    digitalWrite(PIN_SEL[i], HIGH); // Enciende solo el dígito i
    delayMicroseconds(TIEMPO_DIGITO_US);
  }
  apagarTodosLosDigitos();
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);

  // 74HC595
  pinMode(PIN_SER, OUTPUT);
  pinMode(PIN_SRCLK, OUTPUT);
  pinMode(PIN_RCLK, OUTPUT);
  digitalWrite(PIN_SRCLK, LOW);
  digitalWrite(PIN_RCLK, LOW);
  enviarSegmentos(0x00);            // Todo apagado al inicio

  // Selección de dígitos
  for (uint8_t i = 0; i < NUM_DIG; i++) {
    pinMode(PIN_SEL[i], OUTPUT);
    digitalWrite(PIN_SEL[i], LOW);
  }

  // Separadores: encendidos fijos (HIGH)
  pinMode(PIN_SEPARADORES, OUTPUT);
  digitalWrite(PIN_SEPARADORES, HIGH);

  // Pulsadores: entradas con pull-up interno (sin acción por ahora)
  pinMode(PIN_MODE, INPUT_PULLUP);
  pinMode(PIN_INC,  INPUT_PULLUP);
  pinMode(PIN_DEC,  INPUT_PULLUP);
  pinMode(PIN_SET,  INPUT_PULLUP);

  Serial.println("Test display: mostrando 888888");
}

// ---------- Loop ----------
void loop() {
  refrescarDisplay();
}
