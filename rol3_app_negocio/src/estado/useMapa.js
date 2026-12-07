import { useRef, useState } from 'react';
import { cargarZonas, ZONAS_EJEMPLO } from '../datos/zonas';

// Guarda la ListaEnlazada de zonas y obliga a redibujar cuando cambia.
export function useMapa() {
  const ref = useRef(null);
  if (ref.current === null) ref.current = cargarZonas(ZONAS_EJEMPLO).lista;
  const [version, setVersion] = useState(0);

  return {
    lista: ref.current,
    version,
    refrescar: () => setVersion((v) => v + 1),
    reemplazar: (nueva) => {
      ref.current = nueva;
      setVersion((v) => v + 1);
    },
  };
}
