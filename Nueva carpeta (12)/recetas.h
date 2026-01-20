
/*
 Proyecto: Medic_P&G
 Autores: Luis Posso y Gabriel Quinde
 Descripción: Gestión de recetas médicas en archivo .txt
*/

#ifndef RECETAS_H
#define RECETAS_H

#include "citas.h"

#define RUTA_RECETAS "recetas.txt"

typedef struct {
    char cita_id[4];
    char paciente[64];
    char medico[64];
    char especialidad[32];
    char fecha[11];
    char hora[6];
    char texto[256];
} RecetaTxt;

int recetas_append(const RecetaTxt *R);                 // guarda receta
int recetas_crear_desde_cita(const char *id_cita, const char *texto); // mueve cita a CONREC y agrega receta
void recetas_listar_por_paciente(const char *paciente); // muestra recetas del paciente

#endif /* RECETAS_H */
