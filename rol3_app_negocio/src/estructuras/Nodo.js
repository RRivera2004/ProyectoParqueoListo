// Nodo de la lista enlazada. Guarda un dato y la referencia al siguiente nodo.
export class Nodo {
  #dato;
  #siguiente;

  constructor(dato) {
    this.#dato = dato;
    this.#siguiente = null;
  }

  // Devuelve el dato guardado en el nodo.
  getDato() {}

  // Cambia el dato guardado en el nodo.
  setDato(dato) {}

  // Devuelve el nodo siguiente (o null si es el último).
  getSiguiente() {}

  // Cambia el nodo siguiente.
  setSiguiente(nodo) {}
}
