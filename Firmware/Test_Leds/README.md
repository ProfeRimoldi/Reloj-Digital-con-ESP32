# Firmware — Reloj Digital Multiplexado (6 Dígitos, 7 Segmentos)

Esta carpeta contiene el código de firmware para el reloj digital de 6 dígitos de 7 segmentos (cátodo común) controlado mediante un **ESP32**, un registro de desplazamiento **74HC595** y etapas de conmutación con transistores **BC548**.

Actualmente incluye únicamente el programa de prueba **`Test_Leds`**, diseñado para verificar el conexionado, el multiplexado y el encendido de todos los segmentos (`888888`) junto con los separadores.

---

## Estado actual

* **Programa incluido:** `Test_Leds`
* **Función:** Mantiene encendidos todos los segmentos (`a..g`, sin punto decimal por defecto) de los 6 dígitos mediante multiplexado por división de tiempo, dejando los separadores (`D1–D4`) en estado `HIGH` fijo e inicializando los pines de pulsadores con pull-up interno (sin lógica asignada todavía).
* **Salida serie (`115200` baudios):** Imprime `"Test display: mostrando 888888"` al iniciar.

---

## Mapa de pines (Pinout)

### Registro de desplazamiento 74HC595

| Señal | GPIO ESP32 | Función en el código |
| :--- | :---: | :--- |
| `SER` (Datos serie) | `GPIO 23` | `PIN_SER` (`MSBFIRST`) |
| `SRCLK` (Clock de desplazamiento) | `GPIO 18` | `PIN_SRCLK` |
| `RCLK` (Latch / salida paralela) | `GPIO 5` | `PIN_RCLK` |

### Selección de dígitos (`SEL1`–`SEL6`, activos en `HIGH`)

| Dígito | GPIO ESP32 | Observaciones |
| :---: | :---: | :--- |
| `SEL1` | `GPIO 13` | Base del BC548 vía resistencia (~1 kΩ) |
| `SEL2` | `GPIO 12` | **Pin de strapping:** usar pull-down de 10 kΩ a GND |
| `SEL3` | `GPIO 14` | Base del BC548 vía resistencia (~1 kΩ) |
| `SEL4` | `GPIO 27` | Base del BC548 vía resistencia (~1 kΩ) |
| `SEL5` | `GPIO 4` | Base del BC548 vía resistencia (~1 kΩ) |
| `SEL6` | `GPIO 15` | Base del BC548 vía resistencia (~1 kΩ) |

### Separadores y pulsadores

| Señal | GPIO ESP32 | Estado / Configuración en `Test_Leds` |
| :--- | :---: | :--- |
| Separadores (`D1–D4`) | `GPIO 2` | Salida en `HIGH` fijo (**pin de strapping**) |
| `PIN_MODE` | `GPIO 32` | `INPUT_PULLUP` (sin función asignada) |
| `PIN_INC` | `GPIO 33` | `INPUT_PULLUP` (sin función asignada) |
| `PIN_DEC` | `GPIO 25` | `INPUT_PULLUP` (sin función asignada) |
| `PIN_SET` | `GPIO 26` | `INPUT_PULLUP` (sin función asignada) |

---

## Notas de cableado y hardware

* **74HC595 (`OE` y `MR`):** Conectá `OE` a `GND` y `MR` a `3,3 V` (o a `5 V` si alimentás el integrado a `5 V`, verificando en ese caso la compatibilidad de niveles lógicos con el ESP32).
* **Resistencias de segmentos:** Cada salida `Q0..Q7` del 74HC595 debe llevar su resistencia limitadora (aprox. **220–330 Ω**) antes del segmento correspondiente.
* **Etapa de dígitos con BC548:** Cada señal `SEL` va a la base del transistor BC548 a través de una resistencia de aprox. **1 kΩ**, con el **emisor a GND** y el **colector al cátodo** del display correspondiente. Con `SEL` en `HIGH`, el dígito se activa.
* **Precaución con `GPIO 12` (`SEL2`):** Es un pin de *strapping* del ESP32. Si queda en `HIGH` al arrancar, algunos módulos no bootean correctamente. Conviene colocar una resistencia **pull-down de 10 kΩ a GND** en esa línea.
* **Precaución con `GPIO 2` (separadores):** También es pin de *strapping*. Como en este test va a `HIGH` fijo, si el módulo presenta problemas para arrancar o flashear, probá desconectar esa línea durante el reset.

---

## Funcionamiento del código y ajustes

* **Prevención de efecto fantasma (*ghosting*):** Dentro de `refrescarDisplay()`, la función `apagarTodosLosDigitos()` apaga todos los `SEL` antes de actualizar los datos en el 74HC595 y activar el siguiente dígito.
* **Brillo y frecuencia de refresco:** `TIEMPO_DIGITO_US` está definido en `2000` µs (2 ms por dígito, equivalente a ~83 Hz de refresco en 6 dígitos). Si notás brillo bajo o parpadeo, ajustá este valor (por ejemplo, entre `1000` y `3000` µs).
* **Orden de bits y mapeo de segmentos:** El código asume el orden `Q0=a, Q1=b, Q2=c, Q3=d, Q4=e, Q5=f, Q6=g, Q7=dp` con `PATRON_8 = 0b01111111` (o `0b11111111` si querés incluir el punto decimal). Si al mostrar `888888` algún segmento no coincide con tu conexionado, ajustá el patrón o la tabla de mapeo.