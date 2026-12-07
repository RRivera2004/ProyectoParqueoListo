import { useMemo, useState } from 'react';
import { Pressable, ScrollView, StyleSheet, Text, View } from 'react-native';
import CadenaDeNodos from '../componentes/CadenaDeNodos';

// Dibuja la pila de llamadas de mostrarAlReves, paso a paso.
export default function RecursivoScreen({ mapa }) {
  const { lista, version } = mapa;
  const zonas = lista.mostrar();

  // Se recalcula cuando cambia la lista. `traza` guarda cada entrada y salida de la recursión.
  const { traza, resultado } = useMemo(() => {
    const t = [];
    const r = lista.mostrarAlReves(undefined, t);
    return { traza: t, resultado: r };
  }, [lista, version]);

  const [paso, setPaso] = useState(0);
  const pasoActual = Math.min(paso, traza.length);

  // Reconstruye el estado de la pila y la salida aplicando los primeros `pasoActual` eventos.
  const { pila, salida } = useMemo(() => {
    const p = [];
    const s = [];
    traza.slice(0, pasoActual).forEach((e) => {
      if (e.tipo === 'entra') {
        p.push(e);
      } else {
        p.pop();
        if (e.dato !== null) s.push(e.dato);
      }
    });
    return { pila: p, salida: s };
  }, [traza, pasoActual]);

  const ultimo = pasoActual > 0 ? traza[pasoActual - 1] : null;
  const resaltado = ultimo && ultimo.dato ? { [ultimo.dato.id]: ultimo.tipo === 'entra' ? '#1a73e8' : '#1e8e3e' } : {};

  return (
    <ScrollView contentContainerStyle={styles.contenedor}>
      <Text style={styles.titulo}>mostrarAlReves (recursivo)</Text>
      <Text style={styles.sub}>Ruta de regreso del valet: del último nodo al primero.</Text>

      {zonas.length > 0 && <CadenaDeNodos zonas={zonas} resaltados={resaltado} />}

      <View style={styles.fila}>
        <Boton texto="Reiniciar" onPress={() => setPaso(0)} />
        <Boton texto="Paso atrás" onPress={() => setPaso(Math.max(0, pasoActual - 1))} />
        <Boton texto="Paso adelante" onPress={() => setPaso(Math.min(traza.length, pasoActual + 1))} />
        <Boton texto="Todo" onPress={() => setPaso(traza.length)} />
      </View>
      <Text style={styles.sub}>
        Paso {pasoActual} de {traza.length}
        {ultimo ? ` · ${ultimo.tipo === 'entra' ? 'entra a' : 'sale de'} nivel ${ultimo.nivel}` : ''}
      </Text>

      <Text style={styles.label}>Pila de llamadas (la de arriba es la que se ejecuta)</Text>
      <View style={styles.pila}>
        {pila.length === 0 && <Text style={styles.vacio}>pila vacía</Text>}
        {[...pila].reverse().map((e, i) => (
          <View key={e.nivel} style={[styles.marco, i === 0 && styles.marcoTope]}>
            <Text style={styles.marcoTexto}>
              mostrarAlReves({e.dato === null ? 'null' : e.dato.id})
              {e.dato === null ? '  ← caso base' : ''}
            </Text>
          </View>
        ))}
      </View>

      <Text style={styles.label}>Salida (se arma al regresar de cada llamada)</Text>
      <Text style={styles.salida}>
        {salida.length === 0 ? '—' : salida.map((z) => z.id).join('  →  ')}
      </Text>
      {pasoActual === traza.length && traza.length > 0 && (
        <Text style={styles.sub}>Resultado final: {resultado.map((z) => z.id).join(', ')}</Text>
      )}
    </ScrollView>
  );
}

function Boton({ texto, onPress }) {
  return (
    <Pressable onPress={onPress} style={styles.boton}>
      <Text style={styles.botonTexto}>{texto}</Text>
    </Pressable>
  );
}

const styles = StyleSheet.create({
  contenedor: { padding: 16, backgroundColor: '#fff' },
  titulo: { fontSize: 20, fontWeight: 'bold' },
  sub: { color: '#555', marginVertical: 4 },
  label: { marginTop: 12, fontWeight: '600' },
  fila: { flexDirection: 'row', flexWrap: 'wrap', gap: 8, marginVertical: 8 },
  boton: { backgroundColor: '#1a3c6e', paddingVertical: 8, paddingHorizontal: 12, borderRadius: 6 },
  botonTexto: { color: '#fff', fontWeight: '600' },
  pila: { marginVertical: 8, gap: 4 },
  vacio: { color: '#777' },
  marco: { borderWidth: 1, borderColor: '#888', borderRadius: 6, padding: 8, backgroundColor: '#f1f3f4' },
  marcoTope: { backgroundColor: '#d2e3fc', borderColor: '#1a73e8', borderWidth: 2 },
  marcoTexto: { fontFamily: 'monospace' },
  salida: { fontSize: 15, marginVertical: 6 },
});
