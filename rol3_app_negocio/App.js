import { StatusBar } from 'expo-status-bar';
import { useState } from 'react';
import { Pressable, SafeAreaView, StyleSheet, Text, View } from 'react-native';
import MapaScreen from './src/screens/MapaScreen';
import ZonasScreen from './src/screens/ZonasScreen';
import PruebasScreen from './src/screens/PruebasScreen';

const PANTALLAS = {
  Mapa: MapaScreen,
  Zonas: ZonasScreen,
  Pruebas: PruebasScreen,
};

export default function App() {
  const [actual, setActual] = useState('Mapa');
  const Pantalla = PANTALLAS[actual];

  return (
    <SafeAreaView style={styles.contenedor}>
      <View style={styles.menu}>
        {Object.keys(PANTALLAS).map((nombre) => (
          <Pressable key={nombre} onPress={() => setActual(nombre)} style={styles.boton}>
            <Text style={actual === nombre ? styles.activo : styles.texto}>{nombre}</Text>
          </Pressable>
        ))}
      </View>
      <Pantalla />
      <StatusBar style="auto" />
    </SafeAreaView>
  );
}

const styles = StyleSheet.create({
  contenedor: { flex: 1, backgroundColor: '#fff' },
  menu: { flexDirection: 'row', justifyContent: 'space-around', paddingVertical: 12, paddingTop: 40 },
  boton: { padding: 8 },
  texto: { color: '#555' },
  activo: { color: '#000', fontWeight: 'bold' },
});
