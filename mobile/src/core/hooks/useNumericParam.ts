// src/core/hooks/useNumericParam.ts -- Lê um parâmetro numérico da rota e o converte para uso nas telas.
import { useLocalSearchParams } from 'expo-router';

export function useNumericParam(name: string): number {
  const params = useLocalSearchParams<Record<string, string>>();
  return Number(params[name]);
}
