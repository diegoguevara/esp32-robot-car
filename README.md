# Mi Carro Robot con Bluetooth

Este es un carrito que se maneja **desde el celular**, sin cables, como un carro de
control remoto. En esta guía te explico **qué tiene por dentro**, **dónde va cada
cable** y **cómo funciona**. ¡Vamos!

> 📥 **[Descargar la guía en PDF (lista para imprimir)](Mi-Carro-Robot-Bluetooth.pdf)**

![Mi carro robot terminado](imagenes/carro-completo.jpg)

---

## Las piezas del carro (y para qué sirve cada una)

Piensa que el carrito es como un cuerpo pequeño. Cada pieza es una parte de ese cuerpo:

| Pieza | ¿Qué es? | Para qué sirve |
|---|---|---|
| 🧠 **ESP32** | El **cerebro** | Recibe las órdenes del celular por Bluetooth y decide qué hacer. |
| 💪 **L298N** | Los **músculos** | El cerebro es muy pequeño y no tiene fuerza para mover los motores, así que le dice al L298N: *"¡muévelos!"*, y el L298N usa la fuerza de las pilas. |
| ⚙️ **Motores + ruedas** | Las **piernas** | Hacen girar las ruedas para que el carro avance, retroceda o gire. |
| 🔋 **Pilas 4×AA** | La **comida de los músculos** | Le dan energía a los motores (a las ruedas). |
| 🔋 **Batería de 9V** | La **comida del cerebro** | Le da energía al ESP32 (al cerebro). |
| 📱 **Celular con la app** | El **control remoto** | Tú aprietas los botones y el celular le manda las órdenes al cerebro. |

---

## 🔋 ¿Por qué usamos DOS baterías?

Esta es una pregunta muy buena. Usamos **una batería para el cerebro** y **otra para
los motores**. ¿Por qué no una sola?

- Los **motores consumen mucha energía** y, cuando arrancan, hacen "temblar" la
  electricidad.
- Si el **cerebro (ESP32)** compartiera esa misma batería, se marearía con esos
  temblones y **se apagaría y volvería a prender solito**. ¡El carro dejaría de
  responder!

Por eso le damos a cada uno su propia comida:

- **Pilas 4×AA** → solo para los **motores** (los músculos).
- **Batería de 9V** → solo para el **ESP32** (el cerebro), que consume tranquilo y sin
  temblones.

---

## ¿Dónde se conecta cada cable?

Aquí está lo más importante: **cada cablecito tiene su lugar**. Vamos por partes.

### 1) Cables del cerebro (ESP32) al músculo (L298N)

![El ESP32 de cerca](imagenes/diagrama1.png)

Son **5 cables**. Conecta cada punto del L298N al punto que dice del ESP32:

| Del **L298N** | Va al **ESP32** | ¿Para qué? |
|---|---|---|
| `IN1` | `D12` | Decir a la rueda derecha para dónde girar |
| `IN2` | `D14` | Decir a la rueda derecha para dónde girar |
| `IN3` | `D27` | Decir a la rueda izquierda para dónde girar |
| `IN4` | `D26` | Decir a la rueda izquierda para dónde girar |
| `GND` | `GND` | 🟢 **Cable de "tierra" (¡muy importante!)** |

> 🟢 **El cable GND es súper importante.** Es como cuando dos amigos se ponen de
> acuerdo para hablar el mismo idioma. Sin ese cable, el cerebro y el músculo **no se
> entienden** y el carro no hace caso. ¡No lo olvides!


### 2) Cables de las pilas de los motores (4×AA)

| Cable de las pilas | Va al **L298N** |
|---|---|
| Rojo (+) | Tornillo `+12V` |
| Negro (−) | Tornillo `GND` |

> 💡 Aunque diga "12V", **no necesitas 12 voltios**. Nuestras pilas dan como 6 voltios
> y funcionan perfecto. Es solo el nombre del huequito.

![Baterias para el motor](imagenes/diagrama2.png)

### 3) Cables de la batería del cerebro (9V)

| Cable de la batería 9V | Va al **ESP32** |
|---|---|
| Rojo (+) | Pin `VIN` |
| Negro (−) | Pin `GND` |

> 🔌 **Un truco que usamos nosotros:** conectar los cables directo a los pines
> `VIN` y `GND` **sí funciona**, pero para que sea más fácil (¡y sin soldar!) le
> pusimos al ESP32 una **base** (una placa de expansión donde el ESP32 se
> encaja encima). Esa base tiene un **conector especial para la batería de 9V**,
> así solo enchufamos la batería a la base y listo. ¡Mucho más cómodo para
> manos pequeñas! 🙌

<!-- Así se ve el cerebro (ESP32) de cerca, con sus cablecitos: -->
<!-- ![El ESP32 de cerca](imagenes/diagrama1.png) -->

<!-- ![El ESP32 de cerca](imagenes/esp32-de-cerca.jpg) -->

---

## 🎮 ¿Cómo funciona? (¡la parte mágica!)

El celular y el carro hablan usando **letras secretas**. Cuando aprietas un botón en la
app, el celular manda **una letra** por Bluetooth, y el cerebro sabe qué hacer con ella:

| Aprietas... | El celular manda la letra | El carro... |
|---|---|---|
| ⬆️ Adelante | **`F`** *(de "Forward")* | avanza |
| ⬇️ Atrás | **`B`** *(de "Backward")* | retrocede |
| ⬅️ Izquierda | **`L`** *(de "Left")* | gira a la izquierda |
| ➡️ Derecha | **`R`** *(de "Right")* | gira a la derecha |
| ✋ Sueltas el botón | **`S`** *(de "Stop")* | **se detiene** |

Un ejemplo paso a paso:

1. Tú aprietas la **flecha de adelante** ⬆️ en el celular.
2. El celular manda la letra **`F`** al carro por Bluetooth.
3. El cerebro (ESP32) recibe la **`F`** y les dice a los motores: **"¡adelante!"**.
4. Cuando **sueltas** el botón, el celular manda la **`S`** y el carro **se para**. 🛑

> 🛟 **Truco de seguridad:** si el celular se aleja mucho o se apaga el Bluetooth, el
> carro **se detiene solito** para que no se choque. ¡Está programado así!

---

## 📱 La app para manejarlo

Necesitas una app **gratis** en un celular **Android**. Nosotros usamos esta:

👉 **Descárgala aquí:**
https://play.google.com/store/apps/details?id=com.giristudio.hc05.bluetooth.arduino.control

📷 **O apunta la cámara del celular a este código QR** para abrir la app directo:

![Código QR para descargar la app](imagenes/qr-app.png)

**Cómo conectarlo y manejarlo** (pide ayuda a un adulto la primera vez). Son dos
partes: primero **emparejar** y luego **conectar la app**.

### Parte A: Empareja el celular con el robot (una sola vez)

**1.** **Prende el carro** (las pilas de los motores y la batería del cerebro).

**2.** En el celular entra a **Ajustes → Bluetooth → Emparejar dispositivo nuevo**
(*Pair new device*). Espera unos segundos y aparecerá **`RobotCar`** en la lista.
¡Tócalo!

<img src="imagenes/conexion-1-emparejar.jpg" class="screen-tall" width="240" alt="Lista de Bluetooth del celular mostrando el dispositivo RobotCar">

**3.** Sale una ventanita que dice **"Pair with RobotCar?"** (¿Emparejar con RobotCar?).
Toca **Pair** (Emparejar).

<img src="imagenes/conexion-2-confirmar.jpg" class="screen-tall" width="240" alt="Ventana para confirmar el emparejamiento con RobotCar">

> ✅ ¡Listo! El celular y el robot ya se conocen. Esto **solo se hace una vez**.

### Parte B: Conecta la app y maneja el carro

**4.** Abre la app **Arduino Bluetooth Control** (el iconito azul).

<img src="imagenes/conexion-3-abrir-app.jpg" class="screen-wide" width="420" alt="Icono de la app Arduino Bluetooth Control en la pantalla del celular">

**5.** Toca el **ícono de conexión** (arriba a la derecha). Abajo aparecerá **`RobotCar`**
en **Paired Devices** (dispositivos emparejados). **Tócalo** para conectar la app con el
robot. El ícono de arriba se pondrá **verde** ✅.

<img src="imagenes/conexion-4-conectar-app.jpg" class="screen-tall" width="240" alt="Lista de la app mostrando RobotCar para conectarse">

**6.** Toca el botón **"Car Controller"** (el carrito verde) para abrir el control.

<img src="imagenes/conexion-5-car-controller.jpg" class="screen-tall" width="240" alt="Menu de la app con la opcion Car Controller senalada con una flecha">

**7.** ¡Aparece el **control con flechas**! Úsalo para mover el carro: **arriba** (adelante),
**abajo** (atrás), **izquierda** y **derecha**. 🎉

<img src="imagenes/conexion-6-joystick.jpg" class="screen-wide" width="460" alt="Pantalla del control con flechas para manejar el RobotCar">

> 🎮 ¡A jugar! Si el carro no responde, revisa que el **ícono de conexión** esté en
> **verde**. Si está en **rojo**, toca otra vez `RobotCar` para reconectar.

---

## 🛠️ Si algo no funciona

- **El carro no se mueve** → revisa que el **cable GND** (verde de importante) esté bien
  conectado entre el ESP32 y el L298N.
- **Una rueda gira al revés** → cambia de lugar los **dos cables de ese motor** en el
  L298N (los tornillos azules).
- **El carro gira para el lado contrario** → eso ya lo arreglamos en el programa. 😉
- **El carro se apaga solo cuando arranca** → puede ser que la batería del cerebro esté
  gastada; ponle una nueva.

---

## 💻 ¿Quieres ver el código?

El **cerebro (ESP32)** funciona gracias a un programa. Si tienes curiosidad de ver
cómo está hecho por dentro, puedes mirar el código fuente aquí:

👉 **[Ver el código `robot.ino` en GitHub](https://github.com/diegoguevara/esp32-robot-car/blob/main/robot.ino)**

---

✨ **¡Felicitaciones!** Ahora sabes cómo está armado tu carro robot, qué hace cada pieza
y cómo lo manejas desde el celular. 🚗💨
