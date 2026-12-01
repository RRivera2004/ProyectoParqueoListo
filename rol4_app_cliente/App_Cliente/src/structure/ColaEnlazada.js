import { Nodo } from "./Nodo";

export class ColaEnlazada {
  #frente;
  #final;
  #tam;

  // Inicializa la cola enlazada vacía
  constructor() {
    this.#frente = null;
    this.#final = null;
    this.#tam = 0;
  }

  // Agrega un elemento al final de la cola
  enqueue(x) {}

  // Retira y devuelve el elemento del frente de la cola
  dequeue() {
    return null;
  }

  // Devuelve el elemento del frente sin retirarlo
  front() {
    return null;
  }

  // Indica si la cola está vacía
  estaVacia() {
    return this.#tam === 0;
  }

  // Devuelve la cantidad de elementos en la cola
  tamano() {
    return this.#tam;
  }

  // Devuelve los elementos de la cola desde el frente al final
  mostrar() {
    return [];
  }
}