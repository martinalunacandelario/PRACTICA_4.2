# Sincronización de Tareas con Semáforos en ESP32

## 📌 Descripción

Este programa implementa un ejemplo práctico de sincronización entre dos tareas en un ESP32 utilizando **FreeRTOS**. El objetivo es demostrar cómo dos tareas pueden coordinarse mediante un **semáforo binario** para controlar un LED de manera alternada: una tarea se encarga de encender el LED y la otra de apagarlo.

---

## 🎯 Objetivo del Ejercicio

- Comprender el uso de **semáforos binarios** como mecanismo de sincronización en FreeRTOS.
- Implementar dos tareas independientes que compartan un recurso (LED).
- Visualizar la alternancia de ejecución mediante mensajes por puerto serie y el comportamiento del LED.

---

## 🧠 Conceptos Clave

### 🔹 FreeRTOS
FreeRTOS es un sistema operativo en tiempo real (RTOS) que permite ejecutar múltiples tareas de forma concurrente en microcontroladores como el ESP32.

### 🔹 Semáforo Binario
Un semáforo binario actúa como un **testigo** que solo una tarea puede poseer a la vez. Se utiliza para:
- **Sincronizar tareas**: una tarea espera a que otra libere el recurso.
- **Proteger recursos compartidos**: evita que dos tareas accedan simultáneamente a un mismo recurso (en este caso, el LED).

### 🔹 Tareas en FreeRTOS
Cada tarea es un bucle infinito que se ejecuta de manera independiente. El scheduler se encarga de distribuir el tiempo de CPU entre ellas.

---

## ⚙️ Funcionamiento del Código

### 1. **Inicialización**
En la función `setup()` se realiza lo siguiente:
- Se inicia la comunicación serie para mostrar mensajes de depuración.
- Se configura el pin del LED como salida.
- Se crea un **semáforo binario** con `xSemaphoreCreateBinary()`.
- Se crean dos tareas con `xTaskCreate()`:
  - `taskEncenderLED`: encargada de encender el LED.
  - `taskApagarLED`: encargada de apagar el LED.
- Se da el semáforo inicialmente con `xSemaphoreGive()` para que la primera tarea pueda ejecutarse.

### 2. **Ejecución de Tareas**

#### Tarea 1: `taskEncenderLED` (Enciende el LED)
```cpp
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
```

#### Tarea 2: `taskApagarLED` (Apaga el LED)

```cpp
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

```
