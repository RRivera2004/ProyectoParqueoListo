import { StatusBar } from 'expo-status-bar';
import { useState } from 'react';
import { Pressable, StyleSheet, Text, View } from 'react-native';
import { useMapa } from './src/estado/useMapa';
import MapaScreen from './src/screens/MapaScreen';
import RecursivoScreen from './src/screens/RecursivoScreen';
import ZonasScreen from './src/screens/ZonasScreen';
import PruebasScreen from './src/screens/PruebasScreen';
import BigOScreen from './src/screens/BigOScreen';

const PANTALLAS = {
  Mapa: MapaScreen,
  Recursivo: RecursivoScreen,
  Zonas: ZonasScreen,
  Pruebas: PruebasScreen,
  BigO: BigOScreen,
};

export default function App() {
  const mapa = useMapa();
  const [actual, setActual] = useState('Mapa');
  const Pantalla = PANTALLAS[actual];

  return (
    <View style={styles.contenedor}>
      <View style={styles.menu}>
        {Object.keys(PANTALLAS).map((nombre) => (
          <Pressable key={nombre} onPress={() => setActual(nombre)} style={styles.boton}>
            <Text style={actual === nombre ? styles.activo : styles.texto}>{nombre}</Text>
          </Pressable>
        ))}
      </View>
      <Pantalla mapa={mapa} />
      <StatusBar style="auto" />
    </View>
  );
}

const styles = StyleSheet.create({
  contenedor: { flex: 1, backgroundColor: '#fff' },
  menu: { flexDirection: 'row', justifyContent: 'space-around', paddingVertical: 12, paddingTop: 44, borderBottomWidth: 1, borderColor: '#ddd' },
  boton: { padding: 8 },
  texto: { color: '#555' },
  activo: { color: '#000', fontWeight: 'bold', textDecorationLine: 'underline' },
});
