import { useMemo } from 'react';
import { ScrollView, StyleSheet, Text, View } from 'react-native';
import { GRUPOS } from '../pruebas/casos';

const texto = (v) => (v === null ? 'null' : JSON.stringify(v));

// Corre todos los casos al abrir la pantalla y muestra esperado | obtenido lado a lado.
export default function PruebasScreen() {
  const resultados = useMemo(
    () =>
      GRUPOS.map((g) => ({
        titulo: g.titulo,
        filas: g.casos.map((c) => {
          let obtenido;
          try {
            obtenido = c.obtenido();
          } catch (e) {
            obtenido = `ERROR: ${e.message}`;
          }
          return { nombre: c.nombre, esperado: c.esperado, obtenido, ok: texto(obtenido) === texto(c.esperado) };
        }),
      })),
    []
  );

  const total = resultados.reduce((n, g) => n + g.filas.length, 0);
  const pasaron = resultados.reduce((n, g) => n + g.filas.filter((f) => f.ok).length, 0);

  return (
    <ScrollView contentContainerStyle={styles.contenedor}>
      <Text style={styles.titulo}>Pruebas de casos límite</Text>
      <Text style={[styles.resumen, pasaron === total ? styles.ok : styles.mal]}>
        {pasaron} de {total} pruebas correctas
      </Text>

      {resultados.map((g) => (
        <View key={g.titulo} style={styles.grupo}>
          <Text style={styles.grupoTitulo}>{g.titulo}</Text>
          <View style={[styles.fila, styles.encabezado]}>
            <Text style={[styles.celda, styles.caso]}>Caso</Text>
            <Text style={styles.celda}>Esperado</Text>
            <Text style={styles.celda}>Obtenido</Text>
            <Text style={styles.marca} />
          </View>
          {g.filas.map((f) => (
            <View key={f.nombre} style={[styles.fila, f.ok ? styles.filaOk : styles.filaMal]}>
              <Text style={[styles.celda, styles.caso]}>{f.nombre}</Text>
              <Text style={styles.celda}>{texto(f.esperado)}</Text>
              <Text style={styles.celda}>{texto(f.obtenido)}</Text>
              <Text style={styles.marca}>{f.ok ? '✔' : '✘'}</Text>
            </View>
          ))}
        </View>
      ))}
    </ScrollView>
  );
}

const styles = StyleSheet.create({
  contenedor: { padding: 12, backgroundColor: '#fff' },
  titulo: { fontSize: 20, fontWeight: 'bold' },
  resumen: { fontSize: 16, fontWeight: '600', marginVertical: 6 },
  ok: { color: '#1e8e3e' },
  mal: { color: '#c0392b' },
  grupo: { marginTop: 14 },
  grupoTitulo: { fontWeight: 'bold', fontSize: 15, marginBottom: 4 },
  fila: { flexDirection: 'row', alignItems: 'center', paddingVertical: 4, borderBottomWidth: 1, borderColor: '#e3e3e3' },
  encabezado: { backgroundColor: '#f1f3f4' },
  filaOk: { backgroundColor: '#f3fbf4' },
  filaMal: { backgroundColor: '#fdecea' },
  celda: { flex: 1, fontSize: 11, paddingHorizontal: 3, fontFamily: 'monospace' },
  caso: { flex: 1.6, fontFamily: undefined },
  marca: { width: 22, textAlign: 'center', fontWeight: 'bold' },
});
