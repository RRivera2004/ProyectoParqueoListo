import { Nodo } from './Nodo';

// Lista enlazada simple con cabeza y cola.
// Guarda las zonas y callejones del parqueo en el orden en que el valet los recorre.
export class ListaEnlazada {
  #cabeza;
  #cola;
  #tamano;

  constructor() {
    this.#cabeza = null;
    this.#cola = null;
    this.#tamano = 0;
  }

  // Agrega x como nuevo primer nodo.
  agregarAlInicio(x) {}

  // Agrega x como nuevo último nodo.
  agregarAlFinal(x) {}

  // Inserta x justo después del nodo que contiene ref. Devuelve false si ref no existe.
  insertarDespuesDe(ref, x) {}

  // Busca x y devuelve el nodo/dato encontrado, o null si no existe.
  buscar(x) {}

  // Elimina el nodo que contiene x. Devuelve false si x no existe. Mantiene cabeza y cola correctas.
  eliminar(x) {}

  // Devuelve la cantidad de nodos.
  tamano() {}

  // Devuelve true si la lista no tiene nodos.
  estaVacia() {}

  // Devuelve (o imprime) los datos de la lista de principio a fin.
  mostrar() {}

  // Recursivo: cuenta los nodos (o suma los espacios libres) desde un nodo dado.
  contarRecursivo(nodo) {}

  // Recursivo: recorre la lista desde el final hacia el inicio (ruta de regreso del valet).
  mostrarAlReves(nodo) {}
}
