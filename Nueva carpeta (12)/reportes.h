
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Reportes básicos (compatibilidad con módulos previos).
*/

#ifndef REPORTES_H
#define REPORTES_H

#include "usuarios.h"
#include "medicos.h"
#include "pacientes.h"
#include "citas.h"

/* Resumen simple (compat) */
void reportes_resumen(const Usuarios *U, const Medicos *M, const Pacientes *P);

#endif /* REPORTES_H */
