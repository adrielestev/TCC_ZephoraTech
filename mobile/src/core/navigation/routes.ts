// src/core/navigation/routes.ts -- Centraliza os caminhos tipados usados para navegar entre as telas do app.
import type { Href } from 'expo-router';

const withEmail = (pathname: string, email?: string): Href =>
  (email ? { pathname, params: { email } } : pathname) as Href;

export const routes = {
  login: '/login' as Href,
  loginWith: (params: { email: string; verified?: string; reset?: string }) =>
    ({ pathname: '/login', params }) as Href,
  register: '/register' as Href,
  verifyEmail: (email?: string) => withEmail('/verify-email', email),
  forgotPassword: (email?: string) => withEmail('/forgot-password', email),
  resetPassword: (email?: string) => withEmail('/reset-password', email),

  home: '/' as Href,
  profile: '/profile' as Href,
  admin: '/admin' as Href,

  newRoom: '/rooms/new' as Href,
  room: (roomId: number) => `/rooms/${roomId}` as Href,
  editRoom: (roomId: number) => `/rooms/${roomId}/edit` as Href,
  roomAccess: (roomId: number) => `/rooms/${roomId}/access` as Href,
  device: (roomId: number, deviceId: number) => `/rooms/${roomId}/devices/${deviceId}` as Href,
  newAutomation: (roomId: number) => `/rooms/${roomId}/automations/new` as Href,
  automation: (roomId: number, automationId: number) =>
    `/rooms/${roomId}/automations/${automationId}` as Href,

  esp32List: '/admin/esp32' as Href,
  newEsp32: '/admin/esp32/new' as Href,

  addEsp32Devices: (esp32Id: number) =>
    ({ pathname: '/admin/esp32/new', params: { id: String(esp32Id) } }) as Href,
  esp32: (esp32Id: number) => `/admin/esp32/${esp32Id}` as Href,

  users: '/admin/users' as Href,
  user: (userId: number) => `/admin/users/${userId}` as Href,
} as const;
