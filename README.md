<div align="center">

# Sistema de piscicultura automatizado

**Un Arduino que maneja los estanques de tilapias de un piscicultor: compuerta del río, luz de noche, alimentación y bomba.**

[![Arduino](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)](https://www.arduino.cc)
[![C++](https://img.shields.io/badge/C++-Arduino-00599C?logo=cplusplus&logoColor=white)](piscicultura/piscicultura.ino)
[![Tinkercad](https://img.shields.io/badge/Tinkercad-simulación-1477D1?logo=autodesk&logoColor=white)](https://www.tinkercad.com/things/b94QKUcbECj-proyecto-individual-jonatan-arauz?sharecode=C9Y-C8v3Ww5aW8-x3lUN2l9L6usivDd0Eegzm9-lsVw)

Proyecto individual · Curso de Robótica · Universidad Nacional de Costa Rica · Noviembre 2026

<br>

<img src="docs/circuito.png" width="560" alt="Circuito en Tinkercad: Arduino Uno, servo, motor con transistor, potenciómetro, fotorresistencia, dos botones y tres LED">

**[Abrir la simulación en Tinkercad](https://www.tinkercad.com/things/b94QKUcbECj-proyecto-individual-jonatan-arauz?sharecode=C9Y-C8v3Ww5aW8-x3lUN2l9L6usivDd0Eegzm9-lsVw)**

</div>

> **EN ·** An Arduino Uno automates a tilapia farm: a servo gate closes when the river runs high, a red light turns on at night, feeding is limited to twice a day and only in daylight, and a pump moves fish to the fishing pond once a day. Counters reset on their own at dawn. Simulated in Tinkercad.

---

## Qué hace

| Parte | Sensor o entrada | Regla | Salida |
|---|---|---|---|
| Compuerta del río | Potenciómetro (nivel del río) | Si el nivel pasa de 600, se cierra; si no, queda abierta | Servo a 90° (cerrada) o 0° (abierta) |
| Luz de noche | Fotorresistencia | Si la luz baja de 700, es de noche | LED rojo encendido |
| Alimentación | Botón | Solo de día y máximo 2 veces por día. Cierra la compuerta durante 10 s para que el agua se asiente | LED azul de "no pasar" |
| Bomba | Botón | Solo de día y 1 vez por día. Bombea 5 s para pasar tilapias al estanque de pesca | Motor por transistor y LED verde |
| Nuevo día | Fotorresistencia | Al pasar de noche a día, los contadores vuelven a 0 | Mensaje en el monitor serie |

Si se presiona un botón fuera de horario o después del límite, el sistema no actúa y explica por qué en el monitor serie.

## Ciclo del programa

```mermaid
flowchart LR
    A["Botón de alimentar"] --> B["Botón de bomba"]
    B --> C["Río → compuerta"]
    C --> D["Luz → LED de noche"]
    D --> E["¿Amaneció? → contadores en 0"]
    E --> F["Estado al monitor"]
    F -->|"cada 0,2 s"| A
```

Cada función sigue el mismo patrón: **leer** el sensor, **decidir** con un umbral y **actuar** sobre la salida.

## Conexiones

| Pin | Componente | Uso |
|---|---|---|
| A0 | Fotorresistencia (divisor de tensión) | Luz ambiente |
| A1 | Potenciómetro, pata central | Nivel del río |
| 2 | Botón (`INPUT_PULLUP`) | Alimentar |
| 3 | Botón (`INPUT_PULLUP`) | Activar la bomba |
| 4 | LED rojo | Luz de noche |
| 5 | LED azul | Aviso de "no pasar" mientras se alimenta |
| 6 | LED verde | Bomba encendida |
| 7 | Base del transistor NPN | Motor de la bomba, con diodo de protección |
| 9 | Servo, señal | Compuerta |

## Ajustes

Todos los valores están al inicio del código, en la sección `AJUSTES`:

| Constante | Valor | Significado |
|---|--:|---|
| `UMBRAL_RIO` | 600 | Por encima, el caudal es alto |
| `UMBRAL_NOCHE` | 700 | Por debajo, es de noche (calibrado en la simulación) |
| `ESPERA_ALIMENTAR` | 10 000 ms | Tiempo con la compuerta cerrada al alimentar |
| `MAX_ALIMENTACIONES` | 2 | Alimentaciones por día |
| `TIEMPO_BOMBA` | 5 000 ms | Duración del bombeo |
| `MAX_BOMBEOS` | 1 | Bombeos por día |

## Cómo probarlo

1. Abrí la [simulación en Tinkercad](https://www.tinkercad.com/things/b94QKUcbECj-proyecto-individual-jonatan-arauz?sharecode=C9Y-C8v3Ww5aW8-x3lUN2l9L6usivDd0Eegzm9-lsVw) y presioná **Iniciar simulación**.
2. Abrí **Código → Monitor en serie** para ver el estado.
3. Girá el potenciómetro para subir el río: la compuerta se cierra al pasar de 600.
4. Bajá la luz de la fotorresistencia: se enciende el LED rojo y los botones ya no alimentan ni encienden la bomba.
5. Volvé a subir la luz: el monitor avisa que amaneció y reinicia los contadores.

Para cargarlo en un Arduino real, abrí [`piscicultura/piscicultura.ino`](piscicultura/piscicultura.ino) con el Arduino IDE. Solo usa la librería `Servo`, que viene incluida.

## Monitor serie

Ejemplo de una sesión (los valores dependen de cómo se muevan el potenciómetro y la luz):

```
Rio: 412 (abierta) | Luz: 845 (dia) | Alimentaciones: 0 | Bombeos: 0
>> ALIMENTANDO (vez 1 de 2): compuerta cerrada, no pasar
>> Fin de alimentacion: vuelve el control por el rio
>> BOMBA ENCENDIDA: pasando tilapias al estanque de pesca
>> Bomba apagada
>> La bomba ya se uso hoy: boton bloqueado
Rio: 731 (cerrada) | Luz: 512 (noche) | Alimentaciones: 1 | Bombeos: 1
>> Es de noche: solo se alimenta de dia
>> AMANECIO: nuevo dia, contadores en 0
```

## Estructura

```
piscicultura/piscicultura.ino   programa completo
docs/circuito.png               circuito en Tinkercad
```

---

<div align="center">

Jónatan Arauz Jarquín · [@MementoMoriX29](https://github.com/MementoMoriX29)

</div>
