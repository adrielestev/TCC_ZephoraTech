// src/ui/Grid.tsx -- Organiza itens em uma grade responsiva que se ajusta à largura disponível.
import { Children, useState, type ReactNode } from 'react';
import { StyleSheet, View, type LayoutChangeEvent } from 'react-native';
import Animated, { FadeInDown } from 'react-native-reanimated';
import { motion, spacing } from './theme';

interface Props {
  children: ReactNode[] | ReactNode;

  minItemWidth?: number;
  gap?: number;
}

export function Grid({ children, minItemWidth = 300, gap = spacing.lg }: Props) {
  const [width, setWidth] = useState(0);
  const columns = Math.max(1, Math.floor((width + gap) / (minItemWidth + gap)));
  const itemWidth = width > 0 ? (width - gap * (columns - 1)) / columns : undefined;

  const onLayout = (e: LayoutChangeEvent) => setWidth(Math.floor(e.nativeEvent.layout.width));

  return (
    <View style={[styles.grid, { gap }]} onLayout={onLayout}>
      {width > 0
        ? Children.map(children, (child, i) => (
            <Animated.View
              entering={FadeInDown.delay(Math.min(i, 8) * motion.stagger).duration(motion.base)}
              style={{ width: itemWidth }}
            >
              {child}
            </Animated.View>
          ))
        : null}
    </View>
  );
}

const styles = StyleSheet.create({
  grid: { flexDirection: 'row', flexWrap: 'wrap', width: '100%' },
});
