
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Reportes simples.
*/

#include "reportes.h"
#include <stdio.h>

void reportes_resumen(const Usuarios *U, const Medicos *M, const Pacientes *P) {
	printf("\n===== Resumen de datos =====\n");
	printf("Usuarios: %d\n", U ? U->count : 0);
	printf("Médicos: %d\n", M ? M->count : 0);
	printf("Pacientes: %d\n", P ? P->count : 0);
}
