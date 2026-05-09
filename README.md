# Controle IR de LEDs com Efeito Onda

Este projeto utiliza um receptor infravermelho e um controle remoto para controlar 3 LEDs com Arduino.
Além do controle individual dos LEDs, o sistema possui ajuste de brilho e um efeito de iluminação em onda utilizando PWM e função seno.

---

# Funcionalidades

* Controle individual de 3 LEDs
* Liga/desliga geral
* Ajuste de brilho
* Efeito “onda” suave com animação senoidal
* Controle via infravermelho (IR)
* Uso de PWM para intensidade luminosa

---

# Componentes Utilizados

* Arduino UNO/Nano
* 3 LEDs
* 3 resistores (220Ω recomendados)
* Receptor IR
* Controle remoto IR
* Jumpers
* Protoboard

---

# Ligações

| Componente  | Pino Arduino |
| ----------- | ------------ |
| Receptor IR | 11           |
| LED 1       | 9            |
| LED 2       | 10           |
| LED 3       | 6            |

---

# Biblioteca Necessária

Instale a biblioteca:

* [IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote?utm_source=chatgpt.com)

Pela IDE Arduino:

```txt
Sketch > Include Library > Manage Libraries
```

Pesquise por:

```txt
IRremote
```

---

# Controles do Controle Remoto

| Botão | Função                     |
| ----- | -------------------------- |
| 1     | Liga/Desliga LED 1         |
| 2     | Liga/Desliga LED 2         |
| 3     | Liga/Desliga LED 3         |
| OFF   | Desliga todos os LEDs      |
| +     | Aumenta brilho             |
| -     | Diminui brilho             |
| Onda  | Ativa/Desativa efeito onda |

---

# Como Funciona o Efeito Onda

O efeito onda utiliza a função seno para gerar uma transição suave de brilho:


O valor calculado é enviado ao PWM dos LEDs usando `analogWrite()`, criando um efeito de respiração/luz pulsante.

---

## Controle IR

O Arduino recebe os códigos do controle remoto utilizando:

```cpp
IrReceiver.decode()
```

Cada botão possui um código hexadecimal associado.

---

## Controle de Brilho

O brilho é controlado por PWM:

```cpp
analogWrite(LED1, brilho);
```

Valores variam entre:

```txt
0 → apagado
255 → brilho máximo
```

---

## Efeito Onda

O efeito é atualizado a cada frame usando `millis()`:

```cpp
if (modoOnda && millis() - ultimoFrame > 20)
```

Isso evita o uso de `delay()` e mantém o sistema responsivo.

---

# Código-Fonte

## Repositório

Você pode colocar o código neste repositório:

```txt
/src/main.ino
```

---

# Possíveis Melhorias

* Efeito RGB
* Fade individual por LED
* Memória do último estado
* Display OLED
* Controle por Bluetooth
* Integração com ESP32/Wi-Fi
* Modos de animação adicionais

---

# Resultado

O projeto cria um sistema simples e eficiente de iluminação controlada por IR, demonstrando:

* PWM
* Controle remoto IR
* Manipulação de brilho
* Animações matemáticas
* Programação não bloqueante com `millis()`

---

# Licença

Projeto livre para estudos e modificações.
