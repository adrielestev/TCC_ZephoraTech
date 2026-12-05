# Zephora App

Aplicativo multiplataforma do Zephora, desenvolvido com Expo, React Native
e TypeScript. Disponibiliza o controle das salas, aparelhos, automações,
usuários e módulos ESP32 em Android, iOS e navegador.

## Execução

```bash
npm install
cp .env.example .env
npm start
```

No PowerShell:

```powershell
Copy-Item .env.example .env
```

Configure a URL da API em `.env`:

```env
EXPO_PUBLIC_API_URL=http://localhost:3333
```

Use o endereço acessível da API conforme o ambiente:

| Ambiente | URL |
| --- | --- |
| Navegador ou simulador iOS | `http://localhost:3333` |
| Emulador Android | `http://10.0.2.2:3333` |
| Celular físico | `http://IP-DO-COMPUTADOR:3333` |

Use HTTPS em ambientes implantados.

## Comandos

```bash
npm run web        # navegador
npm run android    # Android
npm run ios        # iOS
npm run typecheck
npm run build:web
npm run format
npm run format:check
```

## Principais recursos

- autenticação e recuperação de conta;
- gerenciamento de salas e acessos;
- controle manual de dispositivos;
- visualização do estado atual e de sensores;
- criação e acompanhamento de automações;
- administração de usuários e módulos ESP32.

## Estrutura

```text
src/
  app/        rotas com Expo Router
  core/       API, autenticação e armazenamento
  features/   funcionalidades por domínio
  ui/         componentes e identidade visual
assets/       imagens e ícones
```

O aplicativo depende da API iniciada em [`../backend/`](../backend). A URL da
API deve ser configurada sem o sufixo `/api`.
