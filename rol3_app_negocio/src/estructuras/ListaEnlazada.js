import { Nodo } from './Nodo';

// Lista enlazada simple con cabeza y cola.
// Guarda las zonas y callejones del parqueo en el orden en que el valet los recorre.
// `comparar(a, b)` decide cuándo dos datos son "el mismo" (por defecto ===).
export class ListaEnlazada {
  #cabeza;
  #cola;
  #tamano;
  #comparar;

  constructor(comparar = (a, b) => a === b) {
    this.#cabeza = null;
    this.#cola = null;
    this.#tamano = 0;
    this.#comparar = comparar;
  }

  // x puede ser un valor (se compara con `comparar`) o una función criterio (dato) => boolean.
  #coincide(x) {
    return typeof x === 'function' ? x : (dato) => this.#comparar(dato, x);
  }

  // Busca el primer nodo que coincide con x. Devuelve null si no existe.
  #nodoDe(x) {
    const coincide = this.#coincide(x);
    let actual = this.#cabeza;
    while (actual !== null && !coincide(actual.getDato())) {
      actual = actual.getSiguiente();
    }
    return actual;
  }

  // Agrega x como nuevo primer nodo.
  agregarAlInicio(x) {
    const nuevo = new Nodo(x);
    nuevo.setSiguiente(this.#cabeza);
    this.#cabeza = nuevo;
    if (this.#cola === null) this.#cola = nuevo;
    this.#tamano++;
  }

  // Agrega x como nuevo último nodo.
  agregarAlFinal(x) {
    const nuevo = new Nodo(x);
    if (this.#cola === null) {
      this.#cabeza = nuevo;
    } else {
      this.#cola.setSiguiente(nuevo);
    }
    this.#cola = nuevo;
    this.#tamano++;
  }

  // Inserta x justo después del nodo que contiene ref. Devuelve false si ref no existe.
  insertarDespuesDe(ref, x) {
    const anterior = this.#nodoDe(ref);
    if (anterior === null) return false;
    const nuevo = new Nodo(x);
    nuevo.setSiguiente(anterior.getSiguiente());
    anterior.setSiguiente(nuevo);
    if (anterior === this.#cola) this.#cola = nuevo;
    this.#tamano++;
    return true;
  }

  // Busca x y devuelve el dato guardado en la lista, o null si no existe.
  // x puede ser una función criterio: buscar((z) => z.ocupados < z.capacidad) = primera zona con espacio.
  buscar(x) {
    const nodo = this.#nodoDe(x);
    return nodo === null ? null : nodo.getDato();
  }

  // Elimina el nodo que contiene x. Devuelve false si x no existe. Mantiene cabeza y cola correctas.
  eliminar(x) {
    const coincide = this.#coincide(x);
    let anterior = null;
    let actual = this.#cabeza;
    while (actual !== null && !coincide(actual.getDato())) {
      anterior = actual;
      actual = actual.getSiguiente();
    }
    if (actual === null) return false;

    if (anterior === null) {
      this.#cabeza = actual.getSiguiente();
    } else {
      anterior.setSiguiente(actual.getSiguiente());
    }
    if (actual === this.#cola) this.#cola = anterior;
    this.#tamano--;
    return true;
  }

  // Devuelve la cantidad de nodos.
  tamano() {
    return this.#tamano;
  }

  // Devuelve true si la lista no tiene nodos.
  estaVacia() {
    return this.#tamano === 0;
  }

  // Devuelve los datos de la lista, de la cabeza a la cola, en un arreglo.
  mostrar() {
    const datos = [];
    let actual = this.#cabeza;
    while (actual !== null) {
      datos.push(actual.getDato());
      actual = actual.getSiguiente();
    }
    return datos;
  }

  // Recursivo: suma valor(dato) de cada nodo desde `nodo` hasta el final.
  // Con el valor por defecto cuenta nodos; con (z) => z.capacidad - z.ocupados suma espacios libres.
  contarRecursivo(nodo = this.#cabeza, valor = () => 1) {
    if (nodo === null) return 0; // caso base: lista terminada
    return valor(nodo.getDato()) + this.contarRecursivo(nodo.getSiguiente(), valor);
  }

  // Recursivo: devuelve los datos del final al inicio (ruta de regreso del valet).
  // Si se pasa `traza` (un arreglo), registra cada entrada y salida de la pila de llamadas
  // para poder dibujarla: { tipo: 'entra' | 'sale', nivel, dato } (dato = null en el caso base).
  mostrarAlReves(nodo = this.#cabeza, traza = null, nivel = 0) {
    const dato = nodo === null ? null : nodo.getDato();
    if (traza) traza.push({ tipo: 'entra', nivel, dato });

    let resultado = [];
    if (nodo !== null) {
      resultado = this.mostrarAlReves(nodo.getSiguiente(), traza, nivel + 1);
      resultado.push(dato); // primero salen los de más adelante, este va al final
    }

    if (traza) traza.push({ tipo: 'sale', nivel, dato });
    return resultado;
  }
}
