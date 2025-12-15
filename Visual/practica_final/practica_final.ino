// Pines del sensor (mantienen los mismos pines de tu codigo original)
const int trigPin = 9;
const int echoPin = 10;

// Pines de los 3 LEDs
const int ledRojo = 7;   // Para objetos muy cerca
const int ledAzul = 6; // Para objetos acercandose
const int ledVerde = 5;  // Para objetos lejos

// Distancias límite (en centímetros)
const int limiteCerca = 15;
const int limiteLejos = 30;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Configuramos los tres pines de los LEDs como salida
  pinMode(ledRojo, OUTPUT);
  pinMode(ledAzul, OUTPUT);
  pinMode(ledVerde, OUTPUT);
}

void loop() {
  // --- Código para medir distancia (exactamente igual al tuyo) ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH);
  long distancia = duracion * 0.034 / 2;
  // ---------------------------------------------------------------

  // Mostrar distancia en monitor serial
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // --- Lógica para controlar los 3 LEDs ---

  // Primero, apagamos todos los LEDs para asegurarnos de que solo uno se encienda
  digitalWrite(ledRojo, LOW);
  digitalWrite(ledAzul, LOW);
  digitalWrite(ledVerde, LOW);

  if (distancia < limiteCerca) {
    // Si la distancia es menor a 15 cm, encendemos el LED ROJO
    digitalWrite(ledRojo, HIGH);
  } else if (distancia < limiteLejos) {
    // Si NO es menor a 15, pero SÍ es menor a 30, encendemos el AMARILLO
    digitalWrite(ledAzul, HIGH);
  } else {
    // Si no cumple ninguna de las anteriores (está a 30 cm o más), encendemos el VERDE
    digitalWrite(ledVerde, HIGH);
  }

  delay(100);
}
