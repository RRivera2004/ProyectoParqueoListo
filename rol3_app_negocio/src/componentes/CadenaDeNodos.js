import { ScrollView, StyleSheet, Text, View } from 'react-native';

// Color según ocupación: verde (libre), ámbar (llenándose), rojo (lleno).
function colorOcupacion(z) {
  const p = z.capacidad === 0 ? 1 : z.ocupados / z.capacidad;
  if (p >= 1) return '#f8c9c4';
  if (p >= 0.5) return '#fde7b0';
  return '#cdeccf';
}

// Dibuja los nodos como cajitas con flechas. `resaltados` es { [id]: color de borde }.
// `fantasma` = { zona, indice } dibuja un nodo recién eliminado en su lugar, en rojo punteado.
export default function CadenaDeNodos({ zonas, resaltados = {}, fantasma = null }) {
  const items = zonas.map((z) => ({ z, fantasma: false }));
  if (fantasma) items.splice(fantasma.indice, 0, { z: fantasma.zona, fantasma: true });

  return (
    <ScrollView horizontal contentContainerStyle={styles.fila} showsHorizontalScrollIndicator>
      {items.map(({ z, fantasma: esFantasma }, i) => (
        <View key={z.id + (esFantasma ? '-x' : '')} style={styles.item}>
          <View style={styles.etiquetas}>
            <Text style={styles.etiqueta}>{i === 0 && !esFantasma ? 'cabeza' : ' '}</Text>
            <Text style={styles.etiqueta}>
              {i === items.length - 1 && !esFantasma ? 'cola' : ' '}
            </Text>
          </View>
          <View
            style={[
              styles.nodo,
              { backgroundColor: colorOcupacion(z) },
              resaltados[z.id] && { borderColor: resaltados[z.id], borderWidth: 3 },
              esFantasma && styles.fantasma,
            ]}
          >
            <Text style={styles.id}>{z.id}</Text>
            <Text style={styles.nombre} numberOfLines={2}>
              {z.nombre}
            </Text>
            <Text style={styles.dato}>{z.tipo}</Text>
            <Text style={styles.dato}>
              {z.ocupados}/{z.capacidad}
            </Text>
          </View>
          <Text style={styles.flecha}>→</Text>
        </View>
      ))}
      <View style={styles.item}>
        <View style={styles.etiquetas}>
          <Text style={styles.etiqueta}> </Text>
        </View>
        <View style={[styles.nodo, styles.nulo]}>
          <Text style={styles.id}>null</Text>
        </View>
      </View>
    </ScrollView>
  );
}

const styles = StyleSheet.create({
  fila: { flexDirection: 'row', alignItems: 'flex-end', padding: 12 },
  item: { flexDirection: 'column', alignItems: 'center' },
  etiquetas: { height: 16 },
  etiqueta: { fontSize: 11, color: '#666' },
  nodo: {
    width: 104,
    minHeight: 96,
    borderRadius: 8,
    borderWidth: 1,
    borderColor: '#999',
    padding: 6,
    marginHorizontal: 4,
    justifyContent: 'center',
  },
  fantasma: { borderStyle: 'dashed', borderColor: '#c0392b', borderWidth: 2, opacity: 0.7 },
  nulo: { backgroundColor: '#eee', alignItems: 'center', width: 64, minHeight: 96 },
  id: { fontWeight: 'bold', fontSize: 14 },
  nombre: { fontSize: 12 },
  dato: { fontSize: 11, color: '#444' },
  flecha: { fontSize: 20, position: 'absolute', right: -12, top: 52, color: '#333' },
});
