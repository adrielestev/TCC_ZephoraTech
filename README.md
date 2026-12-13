# Zephora

**Controle integrado de salas de aula com aplicativo, API e ESP32.**

O Zephora reúne o gerenciamento de salas e usuários, o controle de aparelhos
e a automação baseada em sensores em uma única solução para ambientes
escolares. O aplicativo se comunica com uma API, que coordena os dados e os
módulos ESP32.

O projeto foi desenvolvido como Trabalho de Conclusão de Curso do M-Tec
Informática para Internet da ETEC Professor Milton Gazzetti, em Presidente
Venceslau (SP).

## Conteúdo

- [Funcionalidades](#funcionalidades)
- [Componentes](#componentes)
- [Arquitetura](#arquitetura)
- [Início rápido](#início-rápido)
- [Estrutura do repositório](#estrutura-do-repositório)
- [Equipe](#equipe)
- [Licença](#licença)

## Funcionalidades

- Gerenciar salas, usuários e permissões de acesso.
- Controlar aparelhos manualmente e por automações.
- Acompanhar sensores de presença e temperatura.
- Cadastrar módulos ESP32 e sincronizar estados e comandos.
- Configurar automações com base em sensores e no estado dos aparelhos.

## Componentes

| Componente | Tecnologias | Responsabilidade |
| --- | --- | --- |
| [Backend](./backend/README.md) | Node.js, Express e SQLite | API, autenticação e dados |
| [Mobile](./mobile/README.md) | React Native, Expo e TypeScript | Aplicativo Android, iOS e web |
| [Firmware ESP32](./esp32/zephora-esp32/README.md) | Arduino C++ | Sensores, atuadores e sincronização |

## Arquitetura

```mermaid
flowchart LR
    user[Usuário] <--> app[Aplicativo web e mobile]
    app <--> api[API REST]
    api <--> db[(SQLite)]
    api <--> device[ESP32, sensores e atuadores]
```

O aplicativo envia operações à API. Os módulos ESP32 sincronizam
periodicamente o estado dos aparelhos e recebem comandos e configurações.

## Início rápido

### Requisitos

- Git.
- Node.js 22.13 ou superior e npm.
- Arduino CLI, somente para compilar ou gravar o firmware.

### Clonar o repositório

```sh
git clone https://github.com/adrielestev/TCC_ZephoraTech.git
cd TCC_ZephoraTech
```

### Iniciar o backend

No primeiro terminal, instale as dependências e crie o arquivo de ambiente:

```powershell
Set-Location backend
npm install
Copy-Item .env.example .env
```

No arquivo `backend/.env`, defina `JWT_SECRET`, `CODE_HMAC_SECRET`,
`OWNER_EMAIL` e `OWNER_PASSWORD`. Execute o comando abaixo duas vezes e use
um resultado diferente para cada segredo:

```sh
node -e "console.log(require('crypto').randomBytes(48).toString('base64url'))"
```

Depois, crie o usuário administrador e inicie a API:

```powershell
npm run db:seed
npm run dev
```

A API ficará disponível em `http://localhost:3333`. Em desenvolvimento,
quando SMTP não está configurado, os e-mails de verificação são exibidos no
terminal do backend.

### Iniciar o aplicativo

Em outro terminal, instale as dependências e inicie a versão web:

```powershell
Set-Location mobile
npm install
Copy-Item .env.example .env
npm run web
```

O arquivo `mobile/.env` define `EXPO_PUBLIC_API_URL`. Use o endereço adequado
ao ambiente:

| Ambiente | URL da API |
| --- | --- |
| Navegador ou simulador iOS | `http://localhost:3333` |
| Emulador Android | `http://10.0.2.2:3333` |
| Aparelho físico | `http://IP-DO-COMPUTADOR:3333` |

Para iniciar o Expo e escolher outra plataforma, use `npm start` no diretório
`mobile`. Para compilar e instalar o firmware, siga o guia do
[ESP32](./esp32/zephora-esp32/README.md).

## Estrutura do repositório

```text
backend/                 API REST e banco SQLite
mobile/                  Aplicativo Expo
esp32/zephora-esp32/     Firmware dos módulos ESP32
LICENSE                  Licença do projeto
```

## Equipe

- Adriel Barbosa Estevan
- Edson Vinicius Freitas Menezes
- Ingrid Beatrice de Oliveira Santos
- José Emílio da Silva Gois

## Licença

Este projeto é distribuído sob a [Licença MIT](./LICENSE).
