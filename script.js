const estado = document.getElementById('estado');
const btnCerradura = document.getElementById('btnCerradura');
const textoBoton = document.getElementById('textoBoton');
const iconoBoton = document.getElementById('iconoBoton');

let estaAbierta = false; // Estado inicial

btnCerradura.addEventListener('click', () => {
  // Determinar la acción a solicitar
  const accion = estaAbierta ? 'cerrar' : 'abrir';
  const ruta = `/${accion}`;

  mostrarEstado('Procesando...', 'ok');

  fetch(ruta)
    .then(respuesta => respuesta.text())
    .then(() => {
      estaAbierta = !estaAbierta; // Invertir estado local
      
      if (estaAbierta) {
        textoBoton.textContent = 'Cerrar Cerradura';
        iconoBoton.textContent = '🔓';
        btnCerradura.classList.remove('cerrada');
        btnCerradura.classList.add('abierta');
        mostrarEstado('Cerradura ABIERTA', 'ok');
      } else {
        textoBoton.textContent = 'Abrir Cerradura';
        iconoBoton.textContent = '🔒';
        btnCerradura.classList.remove('abierta');
        btnCerradura.classList.add('cerrada');
        mostrarEstado('Cerradura CERRADA', 'error'); // Usamos el color de "error" (rojo) para indicar que está asegurada
      }
    })
    .catch(() => {
      mostrarEstado('Error de conexión', 'error');
    });
});

function mostrarEstado(mensaje, tipo) {
  estado.textContent = mensaje;
  estado.className = tipo;
}