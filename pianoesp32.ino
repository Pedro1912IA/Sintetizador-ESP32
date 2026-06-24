// ===== CONFIGURACIÓN DE PINES =====
#define BUZZER1 4

#define BUTTON_C      23  
#define BUTTON_D      22  
#define BUTTON_E      21  
#define BUTTON_F      19  
#define BUTTON_G      18  
#define BUTTON_A      5   
#define BUTTON_B      17  
#define BUTTON_TEMA   15  

void setup() {
  Serial.begin(115200);
  Serial.println("Sintetizador ESP32 - Inicializando sistema...");

  // Se configuran los puertos de entrada con pull-up para detectar cierre de circuito a GND
  pinMode(BUTTON_C, INPUT_PULLUP);
  pinMode(BUTTON_D, INPUT_PULLUP);
  pinMode(BUTTON_E, INPUT_PULLUP);
  pinMode(BUTTON_F, INPUT_PULLUP);
  pinMode(BUTTON_G, INPUT_PULLUP);
  pinMode(BUTTON_A, INPUT_PULLUP);
  pinMode(BUTTON_B, INPUT_PULLUP);
  pinMode(BUTTON_TEMA, INPUT_PULLUP);

  // Se configura el pin de salida para la señal PWM del buzzer
  pinMode(BUZZER1, OUTPUT);

  apagarTodo(); // Se asegura el estado de reposo al iniciar
  Serial.println("Sistema operativo. Listo para la interacción.");
}

// Rutina para deshabilitar la señal de audio
void apagarTodo() {
  noTone(BUZZER1);
}

// Rutina para generar frecuencia de audio en el actuador
void tocarNota(int frecuencia) {
  tone(BUZZER1, frecuencia);
}

// Rutina para la ejecución de secuencias melódicas predefinidas
void tema() {
  int notas[] = { 330, 330, 0, 330, 0, 262, 330, 0, 392, 0, 196 };
  int duracion[] = { 150, 150, 150, 150, 150, 150, 150, 150, 300, 300, 300 };

  // Iteración sobre el array para procesar cada tono
  for(int i = 0; i < 11; i++) {
    if(notas[i] > 0) {
      tocarNota(notas[i]); // Se emite la frecuencia correspondiente
    } else {
      apagarTodo(); // Se aplica silencio si la nota es 0
    }
    delay(duracion[i]);
    apagarTodo(); // Se silencia el buzzer entre transiciones
    delay(50);
  }
}

void loop() {
  // Verificación de prioridad: el botón de tema interrumpe el flujo normal
  if(digitalRead(BUTTON_TEMA) == LOW) {
    Serial.println("Ejecutando secuencia musical...");
    delay(50); 
    while(digitalRead(BUTTON_TEMA) == LOW) { delay(10); } // Bloqueo hasta liberación
    tema();
  }
  // Se verifica secuencialmente el estado de cada entrada de nota
  else if(digitalRead(BUTTON_C) == LOW) { tocarNota(262); }
  else if(digitalRead(BUTTON_D) == LOW) { tocarNota(294); }
  else if(digitalRead(BUTTON_E) == LOW) { tocarNota(330); }
  else if(digitalRead(BUTTON_F) == LOW) { tocarNota(349); }
  else if(digitalRead(BUTTON_G) == LOW) { tocarNota(392); }
  else if(digitalRead(BUTTON_A) == LOW) { tocarNota(440); }
  else if(digitalRead(BUTTON_B) == LOW) { tocarNota(494); }
  // Estado de reposo: se silencia el actuador ante ausencia de entrada
  else {
    apagarTodo(); 
  }
}