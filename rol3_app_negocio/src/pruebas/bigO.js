import { ListaEnlazada } from '../estructuras/ListaEnlazada';

const ahora = () => (typeof performance !== 'undefined' ? performance.now() : Date.now());

// Lista con los números 0..n-1 (el peor caso de buscar/eliminar es el último, n-1).
function listaDe(n) {
  const l = new ListaEnlazada();
  for (let i = 0; i < n; i++) l.agregarAlFinal(i);
  return l;
}

// Repeticiones para que cada medición dure lo suficiente: más repeticiones cuando n es chico.
const repeticiones = (n) => Math.max(20, Math.floor(2_000_000 / n));

// Cada operación devuelve los microsegundos que tarda UNA operación con n elementos.
const OPERACIONES = [
  {
    nombre: 'agregarAlFinal',
    esperado: 'O(1)',
    porque: 'Con la cola no hay que recorrer la lista.',
    medir(n) {
      const l = new ListaEnlazada();
      const t0 = ahora();
      for (let i = 0; i < n; i++) l.agregarAlFinal(i);
      return ((ahora() - t0) * 1000) / n;
    },
  },
  {
    nombre: 'agregarAlInicio',
    esperado: 'O(1)',
    porque: 'Solo cambia la cabeza.',
    medir(n) {
      const l = new ListaEnlazada();
      const t0 = ahora();
      for (let i = 0; i < n; i++) l.agregarAlInicio(i);
      return ((ahora() - t0) * 1000) / n;
    },
  },
  {
    nombre: 'buscar (último)',
    esperado: 'O(n)',
    porque: 'Hay que recorrer los n nodos hasta el final.',
    medir(n) {
      const l = listaDe(n);
      const k = repeticiones(n);
      const t0 = ahora();
      for (let i = 0; i < k; i++) l.buscar(n - 1);
      return ((ahora() - t0) * 1000) / k;
    },
  },
  {
    nombre: 'eliminar (último)',
    esperado: 'O(n)',
    porque: 'Hay que llegar al penúltimo nodo (se reinserta con O(1) para repetir).',
    medir(n) {
      const l = listaDe(n);
      const k = repeticiones(n);
      const t0 = ahora();
      for (let i = 0; i < k; i++) {
        l.eliminar(n - 1);
        l.agregarAlFinal(n - 1);
      }
      return ((ahora() - t0) * 1000) / k;
    },
  },
];

// Los recursivos usan n más chicos: con n grande se desborda la pila de llamadas.
const RECURSIVAS = [
  {
    nombre: 'contarRecursivo',
    esperado: 'O(n)',
    porque: 'Una llamada por nodo.',
    medir(n) {
      const l = listaDe(n);
      const k = Math.max(50, Math.floor(200000 / n));
      for (let i = 0; i < 5; i++) l.contarRecursivo(); // calentamiento
      const t0 = ahora();
      for (let i = 0; i < k; i++) l.contarRecursivo();
      return ((ahora() - t0) * 1000) / k;
    },
  },
  {
    nombre: 'mostrarAlReves',
    esperado: 'O(n)',
    porque: 'Una llamada por nodo, y cada una hace un push.',
    medir(n) {
      const l = listaDe(n);
      const k = Math.max(50, Math.floor(200000 / n));
      for (let i = 0; i < 5; i++) l.mostrarAlReves(); // calentamiento
      const t0 = ahora();
      for (let i = 0; i < k; i++) l.mostrarAlReves();
      return ((ahora() - t0) * 1000) / k;
    },
  },
];

export const TAMANOS = [1000, 10000, 100000];
export const TAMANOS_RECURSIVOS = [500, 1000, 5000];

function correr(operaciones, tamanos) {
  return operaciones.map((op) => {
    const tiempos = tamanos.map((n) => {
      try {
        return op.medir(n);
      } catch (e) {
        return null; // p. ej. desborde de pila
      }
    });
    return { nombre: op.nombre, esperado: op.esperado, porque: op.porque, tamanos, tiempos };
  });
}

// Mide todo y devuelve las dos tablas. Los tiempos son µs por operación (null = falló).
export function medirTodo() {
  return {
    iterativas: correr(OPERACIONES, TAMANOS),
    recursivas: correr(RECURSIVAS, TAMANOS_RECURSIVOS),
  };
}

// Compara el último tiempo con el primero: ¿creció como n (lineal) o se mantuvo (constante)?
export function interpretar(fila) {
  const { tamanos, tiempos } = fila;
  const primero = tiempos[0];
  const ultimo = tiempos[tiempos.length - 1];
  if (!primero || !ultimo) return 'No se pudo medir (se desbordó la pila).';
  const factorN = tamanos[tamanos.length - 1] / tamanos[0];
  const factorT = ultimo / primero;
  // Exponente: tiempo ~ n^e. e cerca de 0 → constante; e cerca de 1 → lineal.
  const e = Math.log(factorT) / Math.log(factorN);
  const tipo = e > 0.5 ? 'crece casi proporcional a n → O(n)' : 'casi no cambia → O(1)';
  return `n creció ×${factorN} y el tiempo ×${factorT.toFixed(1)} (exponente ≈ ${e.toFixed(2)}): ${tipo}.`;
}
