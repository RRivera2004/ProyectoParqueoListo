import { useState } from 'react';
import { Pressable, ScrollView, Share, StyleSheet, Text, TextInput } from 'react-native';
import { cargarZonas, serializarZonas, ZONAS_EJEMPLO } from '../datos/zonas';

// Importar zonas: se pega el texto de datos/zonas.txt y se reconstruye la lista.
export default function ZonasScreen({ mapa }) {
  const [texto, setTexto] = useState(ZONAS_EJEMPLO);
  const [resultado, setResultado] = useState('');

  const cargar = () => {
    const { lista, errores } = cargarZonas(texto);
    if (errores.length > 0) {
      setResultado(`No se cargó:\n${errores.join('\n')}`);
      return;
    }
    mapa.reemplazar(lista);
    setResultado(`Cargadas ${lista.tamano()} zonas.`);
  };

  // Exportar: el texto sale de la lista actual y se recalcula en cada render.
  const exportado = serializarZonas(mapa.lista);
  const compartir = () => Share.share({ message: exportado, title: 'zonas.txt' });

  return (
    <ScrollView contentContainerStyle={styles.contenedor}>
      <Text style={styles.titulo}>Importar zonas</Text>
      <Text style={styles.sub}>Pega el contenido de zonas.txt (id|nombre|tipo|capacidad|ocupados).</Text>
      <TextInput style={styles.caja} value={texto} onChangeText={setTexto} multiline autoCapitalize="none" />
      <Pressable onPress={cargar} style={styles.boton}>
        <Text style={styles.botonTexto}>Cargar zonas</Text>
      </Pressable>
      <Text style={styles.resultado}>{resultado}</Text>

      <Text style={[styles.titulo, styles.espacio]}>Exportar zonas.txt</Text>
      <Text style={styles.sub}>Copia o comparte este texto y guárdalo como datos/zonas.txt.</Text>
      <TextInput style={styles.caja} value={exportado} editable={false} multiline />
      <Pressable onPress={compartir} style={styles.boton}>
        <Text style={styles.botonTexto}>Compartir</Text>
      </Pressable>
    </ScrollView>
  );
}

const styles = StyleSheet.create({
  contenedor: { padding: 16, backgroundColor: '#fff' },
  titulo: { fontSize: 20, fontWeight: 'bold' },
  sub: { color: '#555', marginVertical: 4 },
  caja: {
    borderWidth: 1,
    borderColor: '#bbb',
    borderRadius: 6,
    padding: 8,
    minHeight: 200,
    textAlignVertical: 'top',
    fontFamily: 'monospace',
    marginVertical: 8,
  },
  boton: { backgroundColor: '#1a3c6e', padding: 10, borderRadius: 6, alignSelf: 'flex-start' },
  botonTexto: { color: '#fff', fontWeight: '600' },
  resultado: { marginTop: 10 },
  espacio: { marginTop: 24 },
});
