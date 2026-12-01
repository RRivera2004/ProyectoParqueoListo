import { Nodo } from "./Nodo";

export class PilaEnlazada {
  #tope;
  #tam;

  // Inicializa la pila enlazada vacía
  constructor() {
    this.#tope = null;
    this.#tam = 0;
  }

  // Inserta un elemento en el tope de la pila
  push(x) {}

  // Retira y devuelve el elemento del tope de la pila
  pop() {
    return null;
  }

  // Devuelve el elemento del tope sin retirarlo
  peek() {
    return null;
  }

  // Indica si la pila está vacía
  estaVacia() {
    return this.#tam === 0;
  }

  // Devuelve la cantidad de elementos en la pila
  tamano() {
    return this.#tam;
  }

  // Devuelve los elementos de la pila en un arreglo
  mostrar() {
    return [];
  }
}