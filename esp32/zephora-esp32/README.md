# Zephora ESP32

Firmware C++ para módulos ESP32. Conecta-se ao Wi-Fi, sincroniza os estados
com a API e controla os sensores e atuadores da instalação. Consulte também
o [README principal](../../README.md) e o
[README do backend](../../backend/README.md).

## Requisitos

- Arduino CLI.
- Placa ESP32 e cabo USB de dados.
- A API do Zephora acessível pela rede do módulo.

O projeto usa Arduino ESP32 4.0.0 e ArduinoJson. O arquivo
[`sketch.yaml`](./sketch.yaml) define a placa padrão.

## Configurar a instalação

Antes de compilar, revise as configurações específicas da instalação:

- [`src/hardware/hardware_setup.cpp`](./src/hardware/hardware_setup.cpp)
  define sensores, relés e pinos.
- [`include/portal_password.example.hpp`](./include/portal_password.example.hpp)
  é o modelo da senha exclusiva do portal de configuração.
- [`include/server_ca.example.hpp`](./include/server_ca.example.hpp) é o
  modelo do certificado raiz usado nas conexões HTTPS.

Os arquivos locais `portal_password.hpp` e `server_ca.hpp` são ignorados pelo
Git. Em um clone novo, crie-os a partir dos modelos. Não sobrescreva arquivos
locais existentes.

No PowerShell:

```powershell
Copy-Item include/portal_password.example.hpp include/portal_password.hpp
Copy-Item include/server_ca.example.hpp include/server_ca.hpp
```

No macOS, Linux ou Git Bash:

```sh
cp include/portal_password.example.hpp include/portal_password.hpp
cp include/server_ca.example.hpp include/server_ca.hpp
```

Defina uma senha de 8 a 63 caracteres em `portal_password.hpp`. Para HTTPS,
preencha `server_ca.hpp` com o certificado raiz PEM da API. O modelo vazio
faz a compilação exigir configuração da senha e impede chamadas HTTPS sem o
certificado.

A configuração padrão usa o GPIO 27 para presença, o GPIO 26 para
temperatura e os GPIOs 18, 19, 21 e 22 para quatro relés.

## Compilar e gravar

Na raiz do repositório, entre na pasta `esp32/zephora-esp32`. Se ainda não
configurou o Arduino CLI, inicialize sua configuração:

```sh
cd esp32/zephora-esp32
arduino-cli config init
```

Adicione o índice da placa e instale a plataforma e as bibliotecas:

```sh
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32@4.0.0
arduino-cli lib install ArduinoJson
arduino-cli lib install "DHT sensor library"
arduino-cli lib install "Adafruit Unified Sensor"
```

Conecte a placa, identifique a porta e compile:

```sh
arduino-cli board list
arduino-cli compile .
```

Grave o firmware e abra o monitor serial, substituindo `COM4` pela porta
identificada no passo anterior:

```sh
arduino-cli upload -p COM4 .
arduino-cli monitor -p COM4 -c baudrate=115200
```

Se o upload ficar em `Connecting......`, mantenha o botão **BOOT** pressionado
até a gravação começar.

## Configurar e cadastrar o módulo

Na primeira inicialização, o módulo cria uma credencial e disponibiliza a
rede Wi-Fi `Zephora-XXXXXX`. Conecte-se a ela e abra
[`http://192.168.4.1`](http://192.168.4.1) para configurar o Wi-Fi e a URL da
API.

Depois, no aplicativo, abra **Administração → Módulos ESP32** e cadastre o
módulo usando a credencial exibida no portal.

## Botões

| Ação | Resultado |
| --- | --- |
| Manter BOOT pressionado por 5 segundos | Reabre o portal de configuração. |
| Manter BOOT pressionado por 15 segundos | Restaura a configuração de fábrica. |
| Pressionar EN, RST ou RESET | Reinicia o módulo sem apagar os dados. |

## Comunicação

O módulo envia periodicamente os estados dos aparelhos e sensores para
`POST /api/device-sync` e recebe comandos autorizados. A API avalia as
automações. Sem comunicação, o módulo mantém o último estado conhecido dos
atuadores.

## Estrutura

```text
include/          Configuração e certificado.
src/core/         Lógica independente do Arduino.
src/platform/     Wi-Fi, armazenamento, HTTP e LED.
src/hardware/     Sensores, relés e pinos.
zephora-esp32.ino Ponto de entrada.
```
