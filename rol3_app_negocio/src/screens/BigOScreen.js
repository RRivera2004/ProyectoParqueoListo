import { useState } from 'react';
import { Pressable, ScrollView, StyleSheet, Text, View } from 'react-native';
import { interpretar, medirTodo } from '../pruebas/bigO';

const formato = (us) => {
  if (us === null) return 'error';
  if (us < 1) return us.toFixed(3);
  if (us < 100) return us.toFixed(2);
  return us.toFixed(0);
};

// Experimento Big O: mide cada operación con tres tamaños de n y dibuja barras.
export default function BigOScreen() {
  const [resultado, setResultado] = useState(null);
  const [midiendo, setMidiendo] = useState(false);

  const ejecutar = () => {
    setMidiendo(true);
    // Deja que se dibuje "Midiendo..." antes de bloquear el hilo con la medición.
    setTimeout(() => {
      setResultado(medirTodo());
      setMidiendo(false);
    }, 50);
  };

  return (
    <ScrollView contentContainerStyle={styles.contenedor}>
      <Text style={styles.titulo}>Experimento Big O</Text>
      <Text style={styles.sub}>
        Tiempo de UNA operación (en microsegundos) con tres tamaños de n. Si el tiempo no cambia al
        crecer n es O(1); si crece igual que n es O(n).
      </Text>

      <Pressable onPress={ejecutar} style={styles.boton} disabled={midiendo}>
        <Text style={styles.botonTexto}>{midiendo ? 'Midiendo...' : 'Ejecutar experimento'}</Text>
      </Pressable>

      {resultado && (
        <>
          <Seccion titulo="Operaciones de la lista" filas={resultado.iterativas} />
          <Seccion titulo="Métodos recursivos (n más chicos)" filas={resultado.recursivas} />
        </>
      )}
    </ScrollView>
  );
}

function Seccion({ titulo, filas }) {
  return (
    <View style={styles.seccion}>
      <Text style={styles.seccionTitulo}>{titulo}</Text>
      {filas.map((f) => {
        const maximo = Math.max(...f.tiempos.map((t) => t ?? 0), 1e-9);
        return (
          <View key={f.nombre} style={styles.operacion}>
            <Text style={styles.nombre}>
              {f.nombre} <Text style={styles.esperado}>{f.esperado}</Text>
            </Text>

            <View style={styles.filaTabla}>
              <Text style={[styles.celda, styles.celdaN, styles.encabezado]}>n</Text>
              <Text style={[styles.celda, styles.encabezado]}>µs por operación</Text>
            </View>
            {f.tamanos.map((n, i) => (
              <View key={n} style={styles.filaTabla}>
                <Text style={[styles.celda, styles.celdaN]}>{n.toLocaleString('es')}</Text>
                <View style={styles.celdaBarra}>
                  <View
                    style={[styles.barra, { width: `${Math.max(2, ((f.tiempos[i] ?? 0) / maximo) * 100)}%` }]}
                  />
                  <Text style={styles.valor}>{formato(f.tiempos[i])}</Text>
                </View>
              </View>
            ))}
            <Text style={styles.nota}>{interpretar(f)}</Text>
            <Text style={styles.nota}>{f.porque}</Text>
          </View>
        );
      })}
    </View>
  );
}

const styles = StyleSheet.create({
  contenedor: { padding: 16, backgroundColor: '#fff' },
  titulo: { fontSize: 20, fontWeight: 'bold' },
  sub: { color: '#555', marginVertical: 6 },
  boton: { backgroundColor: '#1a3c6e', padding: 10, borderRadius: 6, alignSelf: 'flex-start', marginVertical: 8 },
  botonTexto: { color: '#fff', fontWeight: '600' },
  seccion: { marginTop: 16 },
  seccionTitulo: { fontSize: 16, fontWeight: 'bold', marginBottom: 6 },
  operacion: { borderWidth: 1, borderColor: '#ddd', borderRadius: 8, padding: 10, marginBottom: 10 },
  nombre: { fontWeight: 'bold', marginBottom: 4 },
  esperado: { color: '#1a73e8' },
  filaTabla: { flexDirection: 'row', alignItems: 'center', marginVertical: 2 },
  celda: { fontSize: 12 },
  celdaN: { width: 72 },
  encabezado: { fontWeight: '600', color: '#555' },
  celdaBarra: { flex: 1, justifyContent: 'center', height: 22 },
  barra: { position: 'absolute', left: 0, height: 22, backgroundColor: '#cfe0fb', borderRadius: 3 },
  valor: { fontSize: 12, marginLeft: 4, fontFamily: 'monospace' },
  nota: { fontSize: 12, color: '#444', marginTop: 4 },
});
