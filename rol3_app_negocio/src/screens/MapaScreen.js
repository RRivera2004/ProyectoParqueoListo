import { useRef, useState } from 'react';
import { Pressable, ScrollView, StyleSheet, Text, TextInput, View } from 'react-native';
import CadenaDeNodos from '../componentes/CadenaDeNodos';
import { espaciosLibres, tieneEspacio } from '../datos/zonas';

// Mapa del parqueo: dibuja la lista enlazada y deja operar sobre ella.
export default function MapaScreen({ mapa }) {
  const { lista, refrescar } = mapa;
  const zonas = lista.mostrar();

  const [idRef, setIdRef] = useState('');
  const [nombre, setNombre] = useState('Zona temporal');
  const [capacidad, setCapacidad] = useState('10');
  const [mensaje, setMensaje] = useState('');
  const [resaltados, setResaltados] = useState({});
  const [fantasma, setFantasma] = useState(null);
  const contador = useRef(zonas.length);
  const temporizador = useRef(null);

  // Resalta un nodo (o muestra el eliminado) y lo apaga a los 2 segundos.
  const destacar = (resaltado, ghost = null) => {
    setResaltados(resaltado);
    setFantasma(ghost);
    clearTimeout(temporizador.current);
    temporizador.current = setTimeout(() => {
      setResaltados({});
      setFantasma(null);
    }, 2000);
  };

  const nuevaZona = () => {
    const cap = parseInt(capacidad, 10);
    if (!Number.isInteger(cap) || cap <= 0) {
      setMensaje('La capacidad debe ser un entero mayor que 0.');
      return null;
    }
    let id;
    do {
      contador.current += 1;
      id = `Z-${String(contador.current).padStart(2, '0')}`;
    } while (lista.buscar({ id }) !== null);
    return { id, nombre: nombre.trim() || 'Sin nombre', tipo: 'Temporal', capacidad: cap, ocupados: 0 };
  };

  const agregar = (alInicio) => {
    const z = nuevaZona();
    if (!z) return;
    alInicio ? lista.agregarAlInicio(z) : lista.agregarAlFinal(z);
    setMensaje(`Agregada ${z.id} ${alInicio ? 'al inicio' : 'al final'}.`);
    destacar({ [z.id]: '#1e8e3e' });
    refrescar();
  };

  const insertar = () => {
    const ref = idRef.trim();
    if (lista.buscar({ id: ref }) === null) {
      setMensaje(`No existe la zona "${ref}": no se insertó nada (false).`);
      return;
    }
    const z = nuevaZona();
    if (!z) return;
    lista.insertarDespuesDe({ id: ref }, z);
    setMensaje(`Insertada ${z.id} justo después de ${ref}.`);
    destacar({ [z.id]: '#1e8e3e' });
    refrescar();
  };

  const eliminar = () => {
    const ref = idRef.trim();
    const zona = lista.buscar({ id: ref });
    if (zona === null) {
      setMensaje(`No existe la zona "${ref}": no se eliminó nada (false).`);
      return;
    }
    const indice = zonas.findIndex((z) => z.id === ref);
    lista.eliminar({ id: ref });
    setMensaje(`Eliminada ${ref}.`);
    destacar({}, { zona, indice });
    refrescar();
  };

  const buscar = () => {
    const ref = idRef.trim();
    const zona = lista.buscar({ id: ref });
    if (zona === null) {
      setMensaje(`Buscar "${ref}": no encontrada (null).`);
      destacar({});
    } else {
      setMensaje(`Encontrada: ${zona.id} · ${zona.nombre} (${zona.ocupados}/${zona.capacidad}).`);
      destacar({ [zona.id]: '#1a73e8' });
    }
  };

  const primeraConEspacio = () => {
    const zona = lista.buscar(tieneEspacio);
    if (zona === null) {
      setMensaje('No hay ninguna zona con espacio (null).');
      destacar({});
    } else {
      setMensaje(`Primera zona con espacio: ${zona.id} · ${zona.nombre} (${zona.ocupados}/${zona.capacidad}).`);
      destacar({ [zona.id]: '#1a73e8' });
    }
  };

  const libres = lista.contarRecursivo(undefined, espaciosLibres);

  return (
    <ScrollView contentContainerStyle={styles.contenedor}>
      <Text style={styles.titulo}>Mapa del parqueo</Text>
      <Text style={styles.sub}>
        {lista.tamano()} nodos · {libres} espacios libres (contarRecursivo)
      </Text>

      {lista.estaVacia() ? (
        <Text style={styles.vacio}>La lista está vacía: cabeza → null</Text>
      ) : (
        <CadenaDeNodos zonas={zonas} resaltados={resaltados} fantasma={fantasma} />
      )}

      <Text style={styles.mensaje}>{mensaje || ' '}</Text>

      <Text style={styles.label}>Zona de referencia (id, ej. Z-03)</Text>
      <TextInput style={styles.input} value={idRef} onChangeText={setIdRef} autoCapitalize="characters" />
      <View style={styles.fila}>
        <Boton texto="Primera con espacio" onPress={primeraConEspacio} />
      </View>
      <View style={styles.fila}>
        <Boton texto="Buscar" onPress={buscar} />
        <Boton texto="Eliminar" onPress={eliminar} />
        <Boton texto="Insertar después" onPress={insertar} />
      </View>

      <Text style={styles.label}>Zona nueva</Text>
      <TextInput style={styles.input} value={nombre} onChangeText={setNombre} placeholder="Nombre" />
      <TextInput
        style={styles.input}
        value={capacidad}
        onChangeText={setCapacidad}
        placeholder="Capacidad"
        keyboardType="number-pad"
      />
      <View style={styles.fila}>
        <Boton texto="Agregar al inicio" onPress={() => agregar(true)} />
        <Boton texto="Agregar al final" onPress={() => agregar(false)} />
      </View>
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
  sub: { color: '#555', marginBottom: 8 },
  vacio: { padding: 24, color: '#777' },
  mensaje: { marginVertical: 8, color: '#222', minHeight: 20 },
  label: { marginTop: 8, fontWeight: '600' },
  input: { borderWidth: 1, borderColor: '#bbb', borderRadius: 6, padding: 8, marginVertical: 4 },
  fila: { flexDirection: 'row', flexWrap: 'wrap', gap: 8, marginVertical: 4 },
  boton: { backgroundColor: '#1a3c6e', paddingVertical: 8, paddingHorizontal: 12, borderRadius: 6 },
  botonTexto: { color: '#fff', fontWeight: '600' },
});
