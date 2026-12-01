export class Nodo {
  #valor;
  #siguiente;

  // Inicializa el nodo con su valor y enlace al siguiente
  constructor(valor) {
    this.#valor = valor;
    this.#siguiente = null;
  }

  // Obtiene el valor almacenado en el nodo
  get valor() {
    return this.#valor;
  }

  // Actualiza el valor almacenado en el nodo
  set valor(nuevoValor) {
    this.#valor = nuevoValor;
  }

  // Obtiene la referencia al siguiente nodo
  get siguiente() {
    return this.#siguiente;
  }

  // Actualiza la referencia al siguiente nodo
  set siguiente(nuevoSiguiente) {
    this.#siguiente = nuevoSiguiente;
  }
}