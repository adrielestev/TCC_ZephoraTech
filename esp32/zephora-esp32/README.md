# Zephora — Firmware ESP32

Firmware em C++ para módulos ESP32, responsável por conectar-se ao Wi-Fi,
comunicar-se com a API e controlar sensores e atuadores ligados ao módulo.

## Tecnologias

Arduino ESP32 4.0.0 · Arduino CLI · ArduinoJson

## Configuração da instalação

Antes da primeira compilação, revise:

- [`src/hardware/hardware_setup.cpp`](./src/hardware/hardware_setup.cpp):
  sensores, relés e pinos usados na instalação;
- [`include/portal_password.h`](./include/portal_password.h):
  senha exclusiva do portal de configuração;
- [`include/server_ca.h`](./include/server_ca.h):
  certificado raiz para conexões HTTPS.

Esta configuração usa como padrão presença no GPIO 27, temperatura no GPIO 26
e quatro relés nos GPIOs 18, 19, 21 e 22.

## Compilação e gravação

Execute os comandos a partir desta pasta. O projeto já fornece
`zephora-esp32.ino` e `sketch.yaml`, que fixa a placa ESP32 padrão.

```powershell
arduino-cli config init
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32@4.0.0
arduino-cli lib install ArduinoJson
arduino-cli lib install "DHT sensor library"
arduino-cli lib install "Adafruit Unified Sensor"

arduino-cli board list
arduino-cli compile .
arduino-cli upload -p COM4 .
arduino-cli monitor -p COM4 -c baudrate=115200
```

Substitua `COM4` pela porta exibida pelo Arduino CLI. Se o upload parar em
`Connecting......`, mantenha o botão **BOOT** pressionado até a gravação iniciar.

## Cadastro e configuração

No primeiro uso, o módulo cria uma credencial única e disponibiliza o ponto
de acesso `Zephora-XXXXXX`. Conecte-se a essa rede e acesse
`http://192.168.4.1` para informar o Wi-Fi e a URL da API.

Depois, registre o módulo no aplicativo, em **Administração → Módulos ESP32**
e informe a credencial exibida pelo portal.

## Botões

| Ação | Resultado |
| --- | --- |
| BOOT por 5 segundos | Reabre o portal de configuração |
| BOOT por 15 segundos | Restaura a configuração de fábrica |
| EN / RST / RESET | Reinicia o módulo sem apagar dados |

## Comunicação

O módulo envia periodicamente o estado dos aparelhos e sensores à API em
`POST /api/device-sync` e recebe comandos autorizados. Configurações físicas,
como pinos e tipos de sensores, são definidas no firmware.

Automações são avaliadas pela API. Sem comunicação, o módulo mantém o último
estado conhecido dos atuadores.

## Estrutura

```text
include/          configuração e certificado
src/core/         lógica independente do Arduino
src/platform/     Wi-Fi, armazenamento, HTTP e LED
src/hardware/     sensores, relés e configuração dos pinos
test/             testes nativos e testes de integração
zephora-esp32.ino ponto de entrada
```
