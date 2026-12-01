// =====================================================
// SISTEMA DE PISCICULTURA - Estanques de tilapias
// Pasos: 1 (río) · 2 (compuerta) · 3 (luz noche) · 4 (alimentar)
//         5 (bomba) · 6 (nuevo día) · 8 (solo de día)
// =====================================================


// ---------- 0. LIBRERÍAS ----------
#include <Servo.h>                    // [Paso 2] control del servo


// ---------- 1. PINES ----------
const int SENSOR_LUZ = A0;                 // [Paso 3] fotorresistencia (punto medio del divisor)
const int NIVEL_RIO = A1;                  // [Paso 1] potenciómetro: pata del medio
const int BOTON_ALIMENTAR = 2;             // [Paso 4] botón de alimentar
const int BOTON_BOMBA = 3;                 // [Paso 5] botón de la bomba
const int LED_NOCHE = 4;                   // [Paso 3] LED rojo
const int LED_NO_PASAR = 5;                // [Paso 4] LED azul
const int LED_BOMBA = 6;                   // [Paso 5] LED verde
const int PIN_BOMBA = 7;                   // [Paso 5] base del transistor (motor)
const int PIN_COMPUERTA = 9;               // [Paso 2] servo: cable de señal


// ---------- 2. AJUSTES ----------
const int UMBRAL_RIO = 600;           // [Paso 2] por encima = caudal alto
const int ANGULO_ABIERTA = 0;         // [Paso 2] servo con la compuerta abierta
const int ANGULO_CERRADA = 90;        // [Paso 2] servo con la compuerta cerrada
const int UMBRAL_NOCHE = 700;         // [Paso 3] por debajo = noche (calibrado)
const unsigned long ESPERA_ALIMENTAR = 10000; // [Paso 4] 10 s
const int MAX_ALIMENTACIONES = 2;     // [Paso 4] veces por día
const unsigned long TIEMPO_BOMBA = 5000;       // [Paso 5] 5 s de bombeo
const int MAX_BOMBEOS = 1;            // [Paso 5] veces por día


// ---------- 3. VARIABLES ----------
int nivel = 0;                        // [Paso 1] última lectura del río
int luz = 0;                          // [Paso 3] última lectura de luz
int alimentacionesHoy = 0;            // [Paso 4] contador de alimentaciones
int bombeosHoy = 0;                   // [Paso 5] contador de bombeos
bool eraDeNoche = false;              // [Paso 6] ¿en la vuelta anterior era de noche?
Servo compuerta;                      // [Paso 2] el servo dentro del programa


// ---------- 4. SETUP ----------
void setup() {
  Serial.begin(9600);                     // [Paso 1] comunicación con la computadora
  pinMode(LED_NOCHE, OUTPUT);             // [Paso 3] pin 4 = salida
  pinMode(LED_NO_PASAR, OUTPUT);          // [Paso 4] pin 5 = salida
  pinMode(BOTON_ALIMENTAR, INPUT_PULLUP); // [Paso 4] pin 2 = entrada con resistencia interna
  pinMode(LED_BOMBA, OUTPUT);             // [Paso 5] pin 6 = salida
  pinMode(PIN_BOMBA, OUTPUT);             // [Paso 5] pin 7 = salida (al transistor)
  pinMode(BOTON_BOMBA, INPUT_PULLUP);     // [Paso 5] pin 3 = entrada con resistencia interna
  compuerta.attach(PIN_COMPUERTA);        // [Paso 2] une el servo con el pin 9
  abrirCompuerta();                       // [Paso 2] al encender, empieza abierta
  luz = analogRead(SENSOR_LUZ);           // [Paso 8] primera lectura de luz antes del loop
}


// ---------- 5. LOOP ----------
void loop() {
  revisarBotonAlimentar();                 // [Paso 4] ¿alguien pidió alimentar?
  revisarBotonBomba();                     // [Paso 5] ¿alguien pidió la bomba?
  controlarCompuerta();                    // [Paso 2] río → compuerta
  controlarLuzNoche();                     // [Paso 3] luz → LED rojo
  revisarNuevoDia();                       // [Paso 6] ¿amaneció? → contadores en 0
  mostrarEstado();                         // [Paso 3] imprime todo en el monitor
  delay(200);                              // [Paso 1] pausa de 0,2 s
}


// ---------- 6. FUNCIONES ----------

// --- Río y compuerta [Paso 2] ---
void controlarCompuerta() {
  nivel = analogRead(NIVEL_RIO);           // LEER el río
  if (nivel > UMBRAL_RIO) {                // DECIDIR: ¿caudal alto?
    cerrarCompuerta();                     // ACTUAR: sí → cerrar
  } else {
    abrirCompuerta();                      //         no → abrir
  }
}

void abrirCompuerta() {
  compuerta.write(ANGULO_ABIERTA);         // gira el servo a 0°
}

void cerrarCompuerta() {
  compuerta.write(ANGULO_CERRADA);         // gira el servo a 90°
}

// --- Luz de noche [Paso 3] ---
void controlarLuzNoche() {
  luz = analogRead(SENSOR_LUZ);            // LEER la luz
  if (luz < UMBRAL_NOCHE) {                // DECIDIR: ¿está oscuro?
    digitalWrite(LED_NOCHE, HIGH);         // ACTUAR: sí → luz roja encendida
  } else {
    digitalWrite(LED_NOCHE, LOW);          //         no → apagada
  }
}

// --- Nuevo día [Paso 6] ---
void revisarNuevoDia() {
  bool esDeNoche = (luz < UMBRAL_NOCHE);              // ¿ahora es de noche? (sí/no)
  if (eraDeNoche && !esDeNoche) {                     // antes noche Y ahora NO noche = amaneció
    alimentacionesHoy = 0;                            // reinicia el contador de alimentar
    bombeosHoy = 0;                                   // reinicia el contador de la bomba
    Serial.println(">> AMANECIO: nuevo dia, contadores en 0");
  }
  eraDeNoche = esDeNoche;                             // lo de ahora pasa a ser "lo de antes"
}

// --- Alimentar [Paso 4] ---
void revisarBotonAlimentar() {
  if (digitalRead(BOTON_ALIMENTAR) == LOW) {          // ¿presionado? (LOW = presionado)
    if (luz < UMBRAL_NOCHE) {                         // [Paso 8] ¿es de noche?
      Serial.println(">> Es de noche: solo se alimenta de dia");
    } else if (alimentacionesHoy < MAX_ALIMENTACIONES) { // ¿quedan alimentaciones hoy?
      alimentar();
    } else {
      Serial.println(">> Ya se alimento 2 veces hoy: boton bloqueado");
    }
    while (digitalRead(BOTON_ALIMENTAR) == LOW) { }   // espera a que suelten el botón
  }
}

void alimentar() {
  alimentacionesHoy++;                                // suma 1 al contador
  Serial.print(">> ALIMENTANDO (vez ");
  Serial.print(alimentacionesHoy);
  Serial.println(" de 2): compuerta cerrada, no pasar");

  cerrarCompuerta();                                  // 1. cierra el paso de agua
  digitalWrite(LED_NO_PASAR, HIGH);                   // 2. aviso azul a visitantes
  delay(ESPERA_ALIMENTAR);                            // 3. espera 10 s (asienta el agua)
  digitalWrite(LED_NO_PASAR, LOW);                    // 4. apaga el aviso

  Serial.println(">> Fin de alimentacion: vuelve el control por el rio");
}

// --- Bomba [Paso 5] ---
void revisarBotonBomba() {
  if (digitalRead(BOTON_BOMBA) == LOW) {              // ¿presionado?
    if (luz < UMBRAL_NOCHE) {                         // [Paso 8] ¿es de noche?
      Serial.println(">> Es de noche: la bomba solo se usa de dia");
    } else if (bombeosHoy < MAX_BOMBEOS) {            // ¿queda el bombeo de hoy?
      activarBomba();
    } else {
      Serial.println(">> La bomba ya se uso hoy: boton bloqueado");
    }
    while (digitalRead(BOTON_BOMBA) == LOW) { }       // espera a que suelten el botón
  }
}

void activarBomba() {
  bombeosHoy++;                                       // suma 1 al contador
  Serial.println(">> BOMBA ENCENDIDA: pasando tilapias al estanque de pesca");

  digitalWrite(PIN_BOMBA, HIGH);                      // 1. transistor abre el camino → motor gira
  digitalWrite(LED_BOMBA, HIGH);                      // 2. alerta verde
  delay(TIEMPO_BOMBA);                                // 3. bombea 5 s
  digitalWrite(PIN_BOMBA, LOW);                       // 4. transistor cierra → motor para
  digitalWrite(LED_BOMBA, LOW);                       // 5. apaga la alerta

  Serial.println(">> Bomba apagada");
}

// --- Monitor [Paso 3] ---
void mostrarEstado() {
  Serial.print("Rio: ");
  Serial.print(nivel);
  Serial.print(nivel > UMBRAL_RIO ? " (cerrada)" : " (abierta)");
  Serial.print(" | Luz: ");
  Serial.print(luz);
  Serial.print(luz < UMBRAL_NOCHE ? " (noche)" : " (dia)");
  Serial.print(" | Alimentaciones: ");          // [Paso 4]
  Serial.print(alimentacionesHoy);              // [Paso 4]
  Serial.print(" | Bombeos: ");                 // [Paso 5]
  Serial.println(bombeosHoy);                   // [Paso 5]
}
