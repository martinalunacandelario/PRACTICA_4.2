#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// Definición del pin del LED
const int ledPin = 2;  // LED integrado en la mayoría de placas ESP32

// Declaración del semáforo (handle)
SemaphoreHandle_t xSemaphore = NULL;

// Prototipos de las tareas
void taskEncenderLED(void *parameter);
void taskApagarLED(void *parameter);

void setup() {
  // Inicializar comunicación serie para debugging
  Serial.begin(115200);
  delay(100);
  Serial.println("Iniciando programa con dos tareas sincronizadas...");
  
  // Configurar el pin del LED como salida
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);  // Asegurar que el LED comienza apagado
  
  // Crear el semáforo binario
  xSemaphore = xSemaphoreCreateBinary();
  
  // Verificar que el semáforo se creó correctamente
  if (xSemaphore != NULL) {
    Serial.println("Semáforo creado correctamente");
    
    // Crear la tarea que enciende el LED (prioridad 1)
    xTaskCreate(
      taskEncenderLED,   // Función de la tarea
      "Encender LED",    // Nombre de la tarea
      2048,              // Tamaño de la pila (bytes)
      NULL,              // Parámetro a pasar
      1,                 // Prioridad
      NULL               // Handle de la tarea
    );
    
    // Crear la tarea que apaga el LED (prioridad 1)
    xTaskCreate(
      taskApagarLED,     // Función de la tarea
      "Apagar LED",      // Nombre de la tarea
      2048,              // Tamaño de la pila (bytes)
      NULL,              // Parámetro a pasar
      1,                 // Prioridad
      NULL               // Handle de la tarea
    );
    
    // Dar el semáforo inicialmente para que la primera tarea pueda ejecutarse
    xSemaphoreGive(xSemaphore);
    Serial.println("Semáforo inicializado, tareas creadas");
    
  } else {
    Serial.println("ERROR: No se pudo crear el semáforo");
  }
}

void loop() {
  // El loop principal se deja vacío porque todo se maneja con FreeRTOS
  // Pero podemos poner un delay para que no consuma CPU innecesariamente
  vTaskDelay(pdMS_TO_TICKS(1000));
}

// Tarea que enciende el LED
void taskEncenderLED(void *parameter) {
  Serial.println("Tarea Encender LED iniciada");
  
  while (true) {
    // Esperar a obtener el semáforo (bloquea hasta que esté disponible)
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      // Encender el LED
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ENCENDIDO");
      
      // Mostrar en qué núcleo se está ejecutando
      Serial.print("Ejecutando en núcleo: ");
      Serial.println(xPortGetCoreID());
      
      // Esperar un momento para que se vea el LED encendido
      vTaskDelay(pdMS_TO_TICKS(1000));
      
      // Liberar el semáforo para que la otra tarea pueda ejecutarse
      xSemaphoreGive(xSemaphore);
      
      // Pequeña pausa adicional antes de volver a intentar
      vTaskDelay(pdMS_TO_TICKS(100));
    }
  }
}

// Tarea que apaga el LED
void taskApagarLED(void *parameter) {
  Serial.println("Tarea Apagar LED iniciada");
  
  while (true) {
    // Esperar a obtener el semáforo (bloquea hasta que esté disponible)
    if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
      // Apagar el LED
      digitalWrite(ledPin, LOW);
      Serial.println("LED APAGADO");
      
      // Mostrar en qué núcleo se está ejecutando
      Serial.print("Ejecutando en núcleo: ");
      Serial.println(xPortGetCoreID());
      
      // Esperar un momento antes de liberar el semáforo
      vTaskDelay(pdMS_TO_TICKS(1000));
      
      // Liberar el semáforo para que la otra tarea pueda ejecutarse
      xSemaphoreGive(xSemaphore);
      
      // Pequeña pausa adicional antes de volver a intentar
      vTaskDelay(pdMS_TO_TICKS(100));
    }
  }
}