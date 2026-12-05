# Zephora

**Automação inteligente para salas de aula**

O Zephora integra uma interface web/mobile, uma API REST, um banco de dados
SQLite e módulos ESP32 para centralizar o controle de recursos escolares.
O sistema permite gerenciar salas e usuários, controlar aparelhos,
acompanhar sensores e configurar regras de automação.

Projeto desenvolvido como Trabalho de Conclusão de Curso no curso M-Tec
Informática para Internet da ETEC Professor Milton Gazzetti, em Presidente
Venceslau - SP.

## Integrantes

- Adriel Barbosa Estevan
- Edson Vinicius Freitas Menezes
- Ingrid Beatrice de Oliveira Santos
- José Emílio da Silva Gois

## Componentes

| Componente | Tecnologia | Responsabilidade |
| --- | --- | --- |
| [`backend/`](./backend) | Node.js, Express e SQLite | API, autenticação, dados e integrações |
| [`mobile/`](./mobile) | React Native, Expo e TypeScript | Aplicativo Android, iOS e web |
| [`esp32/`](./esp32) | Arduino C++ | Controle físico e comunicação dos módulos |

## Funcionalidades

- Controle manual e automatizado de dispositivos;
- gerenciamento de salas, usuários e permissões;
- cadastro e sincronização de módulos ESP32;
- leitura de sensores de presença e temperatura;
- automações baseadas em sensores e estado dos aparelhos;
- autenticação, recuperação de conta e perfis de acesso.

## Arquitetura

```text
Aplicativo web/mobile
        |
        v
API REST + SQLite
        |
        v
ESP32 + sensores e atuadores
```

A interface envia comandos à API. Os módulos ESP32 consultam periodicamente a
API, informam o estado dos dispositivos e aplicam as ações autorizadas.

## Início rápido

### Requisitos

- Node.js 22 ou superior;
- npm;
- Android/iOS ou navegador para o aplicativo;
- Arduino CLI para compilar e gravar o firmware.

### Execução

1. Configure e execute a API em [`backend/`](./backend).
2. Configure e execute o aplicativo em [`mobile/`](./mobile).
3. Compile e instale o firmware conforme [`esp32/zephora-esp32/`](./esp32/zephora-esp32).

A API utiliza `http://localhost:3333` por padrão. Módulos ESP32, aplicativos
executados em celulares físicos e ambientes implantados devem apontar para uma
instância da API acessível por rede ou HTTPS.

## Estrutura

```text
backend/  API REST e banco de dados
mobile/   aplicativo Expo
esp32/    firmware dos módulos ESP32
```

## Licença

Este projeto é distribuído sob a [Licença MIT](./LICENSE).
