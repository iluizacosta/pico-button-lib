<div align="center">

# 🔘 Pico Button Library

**Gerenciamento de eventos de botões com debounce para o Raspberry Pi Pico W**

![Linguagem](https://img.shields.io/badge/linguagem-C11-00599C?logo=c&logoColor=white)
![Plataforma](https://img.shields.io/badge/plataforma-Raspberry%20Pi%20Pico%20W-C51A4A?logo=raspberrypi&logoColor=white)
![SDK](https://img.shields.io/badge/Pico%20SDK-2.3.1-green)
![Placa](https://img.shields.io/badge/placa-BitDogLab-orange)
![Docs](https://img.shields.io/badge/docs-Doxygen-blue)

</div>

---

## Sobre

A **Pico Button Library** é uma biblioteca em C que facilita a leitura de botões no microcontrolador **Raspberry Pi Pico W**, desenvolvida para a placa **BitDogLab**.

Ler um botão parece simples, mas o ruído mecânico (*bounce*) gera leituras falsas e obriga a repetir a mesma lógica em todo projeto. Esta biblioteca resolve isso: ela faz o **debounce por software** e entrega **eventos prontos** para você usar no laço principal.

## Funcionalidades

-  **Debounce por software** de 50 ms, sem usar interrupções
-  **Três tipos de evento:** pressionar, soltar e clicar
-  **Eventos de consumo único:** cada evento é lido uma vez, sem repetição
-  **API pequena e simples:** uma struct e cinco funções
-  **Reutilizável:** crie quantos botões precisar, cada um com seu próprio estado
-  **Documentada com Doxygen**

##  Hardware

Pinos usados no exemplo (placa **BitDogLab**):

| Componente   | GPIO |
|--------------|:----:|
| Botão A      |  5   |
| Botão B      |  6   |
| LED vermelho | 13   |
| LED verde    | 11   |
| LED azul     | 12   |

> Os botões são lidos com **pull-up interno**: nível baixo (`0`) significa pressionado.

##  Início rápido

### Uso básico

```c
#include <stdio.h>
#include "pico/stdlib.h"
#include "library.h"

int main() {
    stdio_init_all();

    struct Button botao;
    button_init(&botao, 5);          // botão A no GPIO 5

    while (true) {
        button_update(&botao);       // sempre chamar a cada iteração

        if (button_was_clicked(&botao)) {
            printf("Clique!\n");
        }

        sleep_ms(5);
    }
}
```

### Vários botões

Cada botão tem a sua própria `struct Button`:

```c
struct Button a, b;
button_init(&a, 5);
button_init(&b, 6);

while (true) {
    button_update(&a);
    button_update(&b);

    if (button_was_pressed(&a)) { /* ... */ }
    if (button_is_pressed(&b))  { /* ... */ }
}
```

## Programa de demonstração

O `main.c` mostra a biblioteca em ação com os botões A e B e o LED RGB:

| Situação                   | LED          |
|----------------------------|--------------|
| Apenas **A** pressionado   | 🩷 Rosa      |
| Apenas **B** pressionado   | 🔵 Azul      |
| Nenhum ou os dois          | ⚫ Apagado   |

Os eventos também são impressos no terminal serial via USB:

```
Botao A pressionado!
Botao A solto!
Clique no botao A!
```

## Referência da API

| Função | Descrição |
|--------|-----------|
| `button_init(button, gpio)` | Configura o GPIO (entrada com pull-up), lê o estado inicial e zera os eventos. |
| `button_update(button)` | Lê o pino, aplica o debounce e gera eventos. Deve ser chamada com frequência. |
| `button_is_pressed(button)` | Retorna o estado atual (já filtrado). **Não** consome eventos. |
| `button_was_pressed(button)` | `true` uma vez quando o botão é pressionado. |
| `button_was_released(button)` | `true` uma vez quando o botão é solto. |
| `button_was_clicked(button)` | `true` uma vez ao completar um clique (pressionar e soltar). |

### Como funcionam os eventos

```
Pino físico:   ‾‾‾‾‾‾|_|‾|__________________|‾|_|‾‾‾‾‾‾
                     ruído   estável 50 ms     ruído
                                │                  │
Estado filtrado:  solto         ▼ pressionado      ▼ solto
Eventos:                 pressed_event      released_event
                                            clicked_event
```

- O estado só muda depois de ficar **estável por 50 ms**.
- `pressed` dispara ao pressionar; `released` e `clicked` disparam ao soltar.
- Cada `button_was_*()` **consome** o evento: a segunda chamada seguida retorna `false`.

## Compilação

### Pré-requisitos

- [Pico SDK](https://github.com/raspberrypi/pico-sdk) **2.3.1**
- CMake **3.13** ou superior
- Toolchain ARM (`arm-none-eabi-gcc`)
- Placa configurada como `pico_w` (já definido no `CMakeLists.txt`)

### Com o VS Code (recomendado)

1. Instale a extensão **Raspberry Pi Pico** e abra a pasta do projeto.
2. Conecte a placa ao computador pelo cabo USB.
3. Coloque a placa em modo de gravação (**BOOTSEL**): segure o botão **BOOTSEL** e pressione o botão **RESET** ao mesmo tempo.
4. Na extensão, clique em **Run Project**. Ele compila o projeto e grava o programa na placa.

### Monitor serial

Para ver as mensagens do `printf` (eventos dos botões), use a extensão **Serial Monitor** do VS Code:

1. Depois de gravar, abra o **Serial Monitor**.
2. Selecione a porta USB da placa.
3. Aperte os botões A e B e acompanhe os eventos no terminal.

### Pela linha de comando

Se preferir não usar o VS Code:

```bash
git clone https://github.com/iluizacosta/pico-button-lib.git
cd pico-button-lib

mkdir build && cd build
cmake ..
make -j4
```

Para gravar manualmente:

1. Coloque a placa em modo **BOOTSEL** (segure **BOOTSEL** e pressione **RESET**).
2. A placa aparece no computador como um disco removível.
3. Copie `build/button-manager-project.uf2` para esse disco.
4. A placa reinicia sozinha e o programa começa a rodar.


## Documentação

A documentação completa é gerada com **Doxygen**:

```bash
sudo apt install doxygen graphviz
doxygen Doxyfile
```

Depois abra `docs/html/index.html` no navegador.

## Estrutura do projeto

```
.
├── main.c              # Programa de demonstração (botões + LED RGB)
├── library.c           # Implementação da biblioteca
├── library.h           # Interface pública (API)
├── CMakeLists.txt      # Configuração de build
├── Doxyfile            # Configuração da documentação
├── docs/
│   └── mainpage.dox    # Página principal do Doxygen
└── pico_sdk_import.cmake
```

## Limitações

- Funciona por **polling**: `button_update()` precisa ser chamada com frequência. Um `sleep_ms()` muito longo no laço pode fazer você perder transições.
- O tempo de debounce é fixo em **50 ms** (`DEBOUNCE_TIME` em `library.c`).
- Não há detecção de clique duplo nem de pressionamento longo.