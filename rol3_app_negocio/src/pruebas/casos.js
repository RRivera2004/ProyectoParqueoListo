import { ListaEnlazada } from '../estructuras/ListaEnlazada';
import { cargarZonas, espaciosLibres, serializarZonas, tieneEspacio, ZONAS_EJEMPLO } from '../datos/zonas';

// Arma una lista de letras: lista('A', 'B') -> A, B
function lista(...valores) {
  const l = new ListaEnlazada();
  valores.forEach((v) => l.agregarAlFinal(v));
  return l;
}

// Cada caso: { nombre, esperado, obtenido: () => valor }. Se compara con JSON.
// Una lista enlazada no tiene capacidad, así que el caso "llena" no aplica;
// se reemplaza por "muchos elementos" con las 8 zonas de ejemplo.
export const GRUPOS = [
  {
    titulo: 'Lista vacía',
    casos: [
      { nombre: 'estaVacia()', esperado: true, obtenido: () => lista().estaVacia() },
      { nombre: 'tamano()', esperado: 0, obtenido: () => lista().tamano() },
      { nombre: 'mostrar()', esperado: [], obtenido: () => lista().mostrar() },
      { nombre: "buscar('X')", esperado: null, obtenido: () => lista().buscar('X') },
      { nombre: "eliminar('X')", esperado: false, obtenido: () => lista().eliminar('X') },
      { nombre: "insertarDespuesDe('X', 'Y')", esperado: false, obtenido: () => lista().insertarDespuesDe('X', 'Y') },
      { nombre: 'contarRecursivo()', esperado: 0, obtenido: () => lista().contarRecursivo() },
      { nombre: 'mostrarAlReves()', esperado: [], obtenido: () => lista().mostrarAlReves() },
    ],
  },
  {
    titulo: 'Un solo elemento',
    casos: [
      { nombre: "agregarAlFinal('A') → mostrar()", esperado: ['A'], obtenido: () => lista('A').mostrar() },
      { nombre: 'tamano()', esperado: 1, obtenido: () => lista('A').tamano() },
      { nombre: "buscar('A')", esperado: 'A', obtenido: () => lista('A').buscar('A') },
      { nombre: 'mostrarAlReves()', esperado: ['A'], obtenido: () => lista('A').mostrarAlReves() },
      {
        nombre: "eliminar('A') → estaVacia()",
        esperado: [true, true],
        obtenido: () => {
          const l = lista('A');
          return [l.eliminar('A'), l.estaVacia()];
        },
      },
      {
        nombre: "eliminar('A') y luego agregarAlFinal('B')",
        esperado: ['B'],
        obtenido: () => {
          const l = lista('A');
          l.eliminar('A');
          l.agregarAlFinal('B');
          return l.mostrar();
        },
      },
      {
        nombre: "agregarAlInicio('A') en vacía, luego agregarAlFinal('B')",
        esperado: ['A', 'B'],
        obtenido: () => {
          const l = new ListaEnlazada();
          l.agregarAlInicio('A');
          l.agregarAlFinal('B');
          return l.mostrar();
        },
      },
    ],
  },
  {
    titulo: 'Valor que no existe',
    casos: [
      { nombre: "buscar('Z') en A,B,C", esperado: null, obtenido: () => lista('A', 'B', 'C').buscar('Z') },
      { nombre: "eliminar('Z') en A,B,C", esperado: false, obtenido: () => lista('A', 'B', 'C').eliminar('Z') },
      {
        nombre: "insertarDespuesDe('Z', 'Y') en A,B,C",
        esperado: false,
        obtenido: () => lista('A', 'B', 'C').insertarDespuesDe('Z', 'Y'),
      },
      {
        nombre: 'tamano() no cambia tras los intentos fallidos',
        esperado: 3,
        obtenido: () => {
          const l = lista('A', 'B', 'C');
          l.eliminar('Z');
          l.insertarDespuesDe('Z', 'Y');
          return l.tamano();
        },
      },
    ],
  },
  {
    titulo: 'Cabeza y cola correctas',
    casos: [
      {
        nombre: "eliminar primero ('A') en A,B,C",
        esperado: ['B', 'C'],
        obtenido: () => {
          const l = lista('A', 'B', 'C');
          l.eliminar('A');
          return l.mostrar();
        },
      },
      {
        nombre: "eliminar último ('C') y luego agregarAlFinal('D')",
        esperado: ['A', 'B', 'D'],
        obtenido: () => {
          const l = lista('A', 'B', 'C');
          l.eliminar('C');
          l.agregarAlFinal('D');
          return l.mostrar();
        },
      },
      {
        nombre: "eliminar del medio ('B') en A,B,C",
        esperado: ['A', 'C'],
        obtenido: () => {
          const l = lista('A', 'B', 'C');
          l.eliminar('B');
          return l.mostrar();
        },
      },
      {
        nombre: "insertarDespuesDe('B', 'C') (después del último) y agregarAlFinal('D')",
        esperado: ['A', 'B', 'C', 'D'],
        obtenido: () => {
          const l = lista('A', 'B');
          l.insertarDespuesDe('B', 'C');
          l.agregarAlFinal('D');
          return l.mostrar();
        },
      },
      {
        nombre: "insertarDespuesDe('A', 'X') (en el medio)",
        esperado: ['A', 'X', 'B'],
        obtenido: () => {
          const l = lista('A', 'B');
          l.insertarDespuesDe('A', 'X');
          return l.mostrar();
        },
      },
    ],
  },
  {
    titulo: 'Recursivos',
    casos: [
      { nombre: 'contarRecursivo() en A,B,C', esperado: 3, obtenido: () => lista('A', 'B', 'C').contarRecursivo() },
      {
        nombre: 'mostrarAlReves() en A,B,C',
        esperado: ['C', 'B', 'A'],
        obtenido: () => lista('A', 'B', 'C').mostrarAlReves(),
      },
      {
        nombre: 'mostrarAlReves() no modifica la lista',
        esperado: ['A', 'B', 'C'],
        obtenido: () => {
          const l = lista('A', 'B', 'C');
          l.mostrarAlReves();
          return l.mostrar();
        },
      },
    ],
  },
  {
    titulo: 'Muchos elementos (zonas de ejemplo)',
    casos: [
      { nombre: 'tamano() con las 8 zonas', esperado: 8, obtenido: () => cargarZonas(ZONAS_EJEMPLO).lista.tamano() },
      {
        nombre: 'contarRecursivo(espacios libres)',
        esperado: 50,
        obtenido: () => cargarZonas(ZONAS_EJEMPLO).lista.contarRecursivo(undefined, espaciosLibres),
      },
      {
        nombre: 'mostrarAlReves() → primer id',
        esperado: 'Z-08',
        obtenido: () => cargarZonas(ZONAS_EJEMPLO).lista.mostrarAlReves()[0].id,
      },
      {
        nombre: 'archivo con línea mala → errores',
        esperado: 1,
        obtenido: () => cargarZonas('Z-01|Solo|tres').errores.length,
      },
    ],
  },
  {
    titulo: 'Exportar y buscar con criterio',
    casos: [
      {
        nombre: 'serializarZonas() reproduce zonas.txt',
        esperado: ZONAS_EJEMPLO,
        obtenido: () => serializarZonas(cargarZonas(ZONAS_EJEMPLO).lista),
      },
      {
        nombre: 'exportar → importar conserva las 8 zonas',
        esperado: 8,
        obtenido: () => cargarZonas(serializarZonas(cargarZonas(ZONAS_EJEMPLO).lista)).lista.tamano(),
      },
      {
        nombre: 'buscar(tieneEspacio) → primera zona con espacio',
        esperado: 'Z-01',
        obtenido: () => cargarZonas(ZONAS_EJEMPLO).lista.buscar(tieneEspacio).id,
      },
      {
        nombre: 'buscar(tieneEspacio) con todo lleno',
        esperado: null,
        obtenido: () => cargarZonas('Z-01|A|Zona|2|2\nZ-02|B|Zona|1|1').lista.buscar(tieneEspacio),
      },
      {
        nombre: 'buscar(tieneEspacio) en lista vacía',
        esperado: null,
        obtenido: () => new ListaEnlazada().buscar(tieneEspacio),
      },
    ],
  },
];
