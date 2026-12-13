# Zephora Backend

API REST do Zephora para autenticação, usuários, salas, aparelhos,
automações e comunicação com os módulos ESP32. Consulte também o
[README principal](../README.md).

## Requisitos

- Node.js 22.13 ou superior.
- npm.

## Início rápido

Na raiz do repositório, entre na pasta do backend e instale as dependências:

```sh
cd backend
npm install
```

Crie o arquivo de ambiente. No PowerShell:

```powershell
Copy-Item .env.example .env
```

No macOS, Linux ou Git Bash:

```sh
cp .env.example .env
```

Em `.env`, defina `JWT_SECRET`, `CODE_HMAC_SECRET`, `OWNER_EMAIL` e
`OWNER_PASSWORD`. Gere cada segredo com o comando abaixo; use um valor
diferente para cada variável:

```sh
node -e "console.log(require('crypto').randomBytes(48).toString('base64url'))"
```

Crie o usuário administrador e inicie a API:

```sh
npm run db:seed
npm run dev
```

A API estará disponível em `http://localhost:3333`. Verifique o serviço em
[`http://localhost:3333/health`](http://localhost:3333/health).

## Configuração

Consulte [`.env.example`](./.env.example) para ver todas as variáveis. Elas
configuram o servidor, o banco SQLite, os uploads, a autenticação, os códigos
de recuperação, o envio de e-mail, a sincronização ESP32 e os limites de
requisições.

O envio por SMTP é obrigatório em produção. Em desenvolvimento, sem SMTP,
as mensagens de e-mail são exibidas no terminal. Em produção, configure
HTTPS, credenciais SMTP e segredos próprios.

## Comandos

| Comando | Descrição |
| --- | --- |
| `npm start` | Inicia o servidor sem reinicialização automática. |
| `npm run dev` | Inicia o servidor com reinicialização automática. |
| `npm run db:seed` | Cria ou atualiza o usuário administrador. |
| `npm run lint` | Verifica o estilo do código JavaScript. |
| `npm run format` | Formata os arquivos suportados. |
| `npm run format:check` | Verifica a formatação sem alterar arquivos. |

## Rotas principais

As rotas da API são agrupadas sob `/api`:

- `/api/auth` para autenticação e recuperação de conta.
- `/api/users` para usuários e perfis.
- `/api/rooms` para salas e acessos.
- `/api/devices` para aparelhos e estados.
- `/api/automations` para regras de automação.
- `/api/esp32` para cadastro dos módulos.
- `/api/device-sync` para comunicação com o firmware.

[`insomnia-export.json`](./insomnia-export.json) contém uma coleção de
requisições para explorar a API no Insomnia.

## Estrutura

```text
src/
  config/       Configuração.
  database/     Schema, inicialização e seed.
  modules/      Funcionalidades da API.
  shared/       Segurança, validação e utilitários.
```
