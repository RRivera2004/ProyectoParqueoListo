import React from "react";
import {Text, View, StyleSheet } from "react-native";
import { Nodo } from "./src/structure/Nodo";
import { PilaEnlazada } from "./src/structure/PilaEnlazada";
import { ColaEnlazada } from "./src/structure/ColaEnlazada";
import { PANTALLAS, AVISOS_BASE } from "./src/constant/clientConfig";

export default function App() {
  const pilaPantallas = new PilaEnlazada();
  const colaAvisos = new ColaEnlazada();
  const nodoPrueba = new Nodo(PANTALLAS[0]);

  return (
    <View style={styles.container}>
      <Text style={styles.titulo}>ParqueoListo — Rol 4 (App del Cliente)</Text>
      <Text style={styles.subtitulo}>Nodo inicial: {nodoPrueba.valor}</Text>

      <View style={styles.caja}>
        <Text style={styles.seccion}>Pantallas del Rol 4:</Text>
        {PANTALLAS.map((pantalla) => (
          <Text key={pantalla}>• {pantalla}</Text>
        ))}
      </View>

      <View style={styles.caja}>
        <Text style={styles.seccion}>Avisos obligatorios:</Text>
        {AVISOS_BASE.map((aviso) => (
          <Text key={aviso}>• {aviso}</Text>
        ))}
      </View>

      <Text style={styles.estado}>
        Pila vacía: {String(pilaPantallas.estaVacia())} | Cola vacía:{" "}
        {String(colaAvisos.estaVacia())}
      </Text>
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    padding: 20,
    justifyContent: "center",
    backgroundColor: "#fff",
  },
  titulo: {
    fontSize: 20,
    fontWeight: "bold",
    marginBottom: 8,
  },
  subtitulo: {
    fontSize: 14,
    marginBottom: 16,
  },
  caja: {
    marginBottom: 16,
  },
  seccion: {
    fontWeight: "bold",
    marginBottom: 4,
  },
  estado: {
    fontSize: 13,
    color: "#444",
  },
});