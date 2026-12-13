import { ListaEnlazada } from '../estructuras/ListaEnlazada';

// Mismo contenido que datos/ejemplo/zonas.txt (columnas del contrato).
export const ZONAS_EJEMPLO = `# id|nombre|tipo|capacidad|ocupados
Z-01|Entrada principal|Callejon|5|2
Z-02|Callejon A|Callejon|6|4
Z-03|Callejon B|Callejon|6|1
Z-04|Callejon C|Callejon|6|0
Z-05|Patio trasero|Zona|10|3
Z-06|Zona VIP|Zona|4|4
Z-07|Calle lateral|Desborde|20|5
Z-08|Salon de eventos|Temporal|12|0`;

// Dos zonas son la misma si tienen el mismo id.
export const mismaZona = (a, b) => a.id === b.id;

export const espaciosLibres = (z) => z.capacidad - z.ocupados;

// Convierte el texto de zonas.txt en una ListaEnlazada. Devuelve { lista, errores }.
export function cargarZonas(texto) {
  const lista = new ListaEnlazada(mismaZona);
  const errores = [];

  texto.split('\n').forEach((linea, i) => {
    const limpia = linea.trim();
    if (limpia === '' || limpia.startsWith('#')) return;

    const c = limpia.split('|');
    const capacidad = Number(c[3]);
    const ocupados = Number(c[4]);
    if (c.length !== 5 || !Number.isInteger(capacidad) || !Number.isInteger(ocupados)) {
      errores.push(`Línea ${i + 1}: se esperaban 5 columnas (id|nombre|tipo|capacidad|ocupados)`);
    } else if (ocupados < 0 || ocupados > capacidad) {
      errores.push(`Línea ${i + 1}: ocupados debe estar entre 0 y la capacidad`);
    } else if (lista.buscar({ id: c[0] }) !== null) {
      errores.push(`Línea ${i + 1}: el id ${c[0]} está repetido`);
    } else {
      lista.agregarAlFinal({ id: c[0], nombre: c[1], tipo: c[2], capacidad, ocupados });
    }
  });

  return { lista, errores };
}

// Convierte la lista de zonas al texto de zonas.txt (contrato): una línea por zona, columnas con |.
export function serializarZonas(lista) {
  const filas = lista
    .mostrar()
    .map((z) => [z.id, z.nombre, z.tipo, z.capacidad, z.ocupados].join('|'));
  return ['# id|nombre|tipo|capacidad|ocupados', ...filas].join('\n');
}

export const tieneEspacio = (z) => z.ocupados < z.capacidad;
