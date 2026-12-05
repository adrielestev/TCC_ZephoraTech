# Zephora API

API REST do Zephora, responsável por autenticação, usuários, salas,
dispositivos, automações e integração com os módulos ESP32.

## Tecnologias

Node.js 22+ · Express 5 · SQLite · JWT · Zod

## Instalação

```bash
npm install
cp .env.example .env
```

No PowerShell:

```powershell
Copy-Item .env.example .env
```

Defina `JWT_SECRET` e `CODE_HMAC_SECRET` com valores seguros e preencha
`OWNER_EMAIL` e `OWNER_PASSWORD` antes de criar o usuário administrador:

```bash
npm run db:seed
npm run dev
```

A API inicia em `http://localhost:3333`. A rota `GET /health` pode ser usada
para verificar o serviço.

## Comandos

```bash
npm start          # executa o servidor
npm run dev        # executa com reinicialização automática
npm test           # executa os testes de integração
npm run db:seed    # cria ou atualiza o usuário owner
npm run format
npm run format:check
```

## Configuração

As variáveis disponíveis estão documentadas em [`.env.example`](./.env.example).
Os principais grupos são:

- servidor e URL pública;
- banco SQLite e diretório de arquivos;
- autenticação e códigos de recuperação;
- envio de e-mail;
- sincronização e detecção de ESP32 offline;
- limites de requisições.

Em produção, configure HTTPS, credenciais SMTP e segredos próprios.

## Integração

Os principais grupos de rotas são disponibilizados sob `/api`:

- `/api/auth` — autenticação e recuperação de conta;
- `/api/users` — usuários e perfis;
- `/api/rooms` — salas e acessos;
- `/api/devices` — aparelhos e estados;
- `/api/automations` — regras de automação;
- `/api/esp32` — cadastro dos módulos;
- `/api/device-sync` — comunicação com o firmware.

O arquivo [`insomnia-export.json`](./insomnia-export.json) contém uma coleção
para testes da API.

## Estrutura

```text
src/
  config/       configuração
  database/     schema, inicialização e seed
  modules/      funcionalidades da API
  shared/       segurança, validação e utilitários
test/           testes de integração
```
