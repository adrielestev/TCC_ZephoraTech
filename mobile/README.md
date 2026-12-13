# Zephora Mobile

Aplicativo multiplataforma do Zephora, desenvolvido com Expo, React Native e
TypeScript. Permite gerenciar salas, aparelhos, automações, usuários e módulos
ESP32 em Android, iOS e navegador. Consulte também o
[README principal](../README.md).

## Requisitos

- Node.js e npm.
- A [API do Zephora](../backend/README.md) em execução.
- Android Studio para usar um emulador Android.
- Xcode no macOS para usar um simulador iOS.

## Início rápido

A partir da raiz do repositório, instale as dependências e crie o arquivo de
ambiente:

```sh
cd mobile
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

Configure `EXPO_PUBLIC_API_URL` em `.env` com o endereço base da API, sem
acrescentar `/api`. Inicie o Expo:

```sh
npm start
```

## Configuração da API

Use um endereço acessível pelo ambiente em que o aplicativo será executado:

| Ambiente | URL da API |
| --- | --- |
| Navegador ou simulador iOS | `http://localhost:3333` |
| Emulador Android | `http://10.0.2.2:3333` |
| Aparelho físico | `http://IP-DO-COMPUTADOR:3333` |

Para um aparelho físico, conecte o computador e o celular à mesma rede e
substitua o endereço pelo IP local do computador. Use HTTPS em ambientes
implantados. Valores prefixados com `EXPO_PUBLIC_` são incluídos no
aplicativo; não coloque segredos neles.

## Comandos

| Comando | Descrição |
| --- | --- |
| `npm start` | Inicia o Expo e permite escolher a plataforma. |
| `npm run web` | Inicia o aplicativo no navegador. |
| `npm run android` | Inicia o aplicativo no Android. |
| `npm run ios` | Inicia o aplicativo no iOS. |
| `npm run lint` | Verifica o estilo do código TypeScript. |
| `npm run typecheck` | Verifica os tipos TypeScript. |
| `npm run build:web` | Gera a versão web para distribuição. |
| `npm run format` | Formata os arquivos suportados. |
| `npm run format:check` | Verifica a formatação sem alterar arquivos. |

## Funcionalidades

- Autenticação e recuperação de conta.
- Gerenciamento de salas e permissões de acesso.
- Controle manual de aparelhos e visualização de seus estados.
- Acompanhamento de sensores e automações.
- Administração de usuários e módulos ESP32.

## Estrutura

```text
src/
  app/        Rotas com Expo Router.
  core/       API, autenticação e armazenamento.
  features/   Funcionalidades por domínio.
  ui/         Componentes e identidade visual.
assets/       Imagens e ícones.
```
