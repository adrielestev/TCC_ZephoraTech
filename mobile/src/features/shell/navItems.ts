// src/features/shell/navItems.ts -- Define os itens de navegação e os critérios de acesso usados pelo menu do app.
import type { IconName } from '@/ui/Icon';

export interface NavItem {
  name: 'index' | 'admin' | 'profile';
  label: string;
  icon: IconName;
  activeIcon: IconName;
  adminOnly?: boolean;
}

export const navItems: NavItem[] = [
  {
    name: 'index',
    label: 'Salas',
    icon: 'home-outline',
    activeIcon: 'home',
  },
  {
    name: 'admin',
    label: 'Administração',
    icon: 'settings-outline',
    activeIcon: 'settings',
    adminOnly: true,
  },
  {
    name: 'profile',
    label: 'Perfil',
    icon: 'person-circle-outline',
    activeIcon: 'person-circle',
  },
];
